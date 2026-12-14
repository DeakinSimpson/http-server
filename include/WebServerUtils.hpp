//
// Created by Deakin Simpson on 28/11/2026.
//

#pragma once
#include <filesystem>
#include <sstream>
#include <fstream>


#include "BufferUtils.hpp"
#include "Request.hpp"

namespace http_server
{
    inline http::Response error_response(const http::HttpError& error)
    {
        std::cerr << "http error: " << error.detail << std::endl;
        const auto code { http::code(error.status) };
        const auto detail { error.detail };
        const std::string json_body {
            std::format(R"({{"status":{},"error":"{}"}})", code, detail)
        };

        http::Response message {};
        message.status_line = http::StatusLine{ "HTTP/1.1", error.status, detail };
        message.field_lines = { {"Content-Type", "application/json"} };

        /* move the json body to the message body */
        const auto* p { reinterpret_cast<const std::byte*>(json_body.data()) };
        message.body.assign(p, p + json_body.size());

        return message;
    }

    inline std::filesystem::path build_relative_path(std::filesystem::path root,
        std::filesystem::path relative_path)
    {
        /* if client is requesting root server index.html */
        if (relative_path == "/")
        {
            relative_path = relative_path / "index.html";
        }

        return root / relative_path.relative_path();
    }

    inline std::expected<std::vector<std::byte>, FileDescriptorError>
    read_file_bytes(std::filesystem::path file_path)
    {
        /* read file */
        std::ifstream file{file_path, std::ios::binary};

        if (!file.good())
        {
            return std::unexpected(FileDescriptorError::ReadError);
        }

        /* get the length of file */
        auto length { std::filesystem::file_size(file_path) };

        /* create vector of bytes to the length */
        std::vector<std::byte> bytes(length);

        /* read the bytes to the vector */
        file.read(  reinterpret_cast<char*>(bytes.data()),
                    static_cast<long>(length));

        return std::move(bytes);
    }

    /**
     * Takes int message and returns the serialized string
     *
     * @param message the message to be converted to a string
     * @return the string version of the message
     */
    inline std::string serialize(const http::Response& message)
    {
        const auto code { http::code(message.status_line.status_code) };
        const auto detail { http::reason_phrase(message.status_line.status_code) };

        /* create status line */
        std::string out {
            std::format("{} {} {}\r\n", message.status_line.version, code, detail)
        };

        /* add field lines */
        for (const auto& [name, value] : message.field_lines)
        {
            out += std::format("{}: {}\r\n", name, value);
        }

        /* add length and connection close */
        out += std::format(
            "Content-Length: {}\r\nConnection: close\r\n\r\n",
            message.body.size());

        /* convert std::vector<std::byte> to char* */
        out.append(reinterpret_cast<const char*>(
            message.body.data()), message.body.size());

        return out;
    }

    inline std::expected<http::Response, http::HttpError> build_get(
    std::unique_ptr<http::Request> request, const std::filesystem::path& root)
    {
        /* create response start_line */
        http::Response response {};
        response.status_line = http::StatusLine{
            "HTTP/1.1", http::StatusCode::Ok, "OK"
        };

        const auto filepath {
            build_relative_path(root, request->request_line.target)
        };

        /* check that the filepath exists */
        if (!std::filesystem::exists(filepath))
        {
            return http_error(http::StatusCode::Not_Found,
                std::format("{} not found", filepath.string()));
        }

        /* read file */
        std::ifstream file{filepath, std::ios::binary};

        /* check that the file is open */
        if (!file.good())
        {
            return http_error(http::StatusCode::Not_Found, "cannot open file");
        }

        auto length { std::filesystem::file_size(filepath) };
        std::vector<std::byte> bytes(length);
        file.read(  reinterpret_cast<char*>(bytes.data()),
                    static_cast<long>(length));

        response.body = std::move(bytes);

        return response;
    }

    inline std::expected<std::unique_ptr<http::Request>, RequestError>
    get_request(Connection& connection)
    {
        Buffer buffer;
        BufferBytes buffer_bytes;

        /* read in request_line */
        auto line_num_bytes {
            readline(connection.get_file_descriptor(), buffer,
                buffer_bytes.data())
        };
        if (!line_num_bytes) { return std::unexpected(line_num_bytes.error()); }
        line_num_bytes = trim_crlf(buffer_bytes.data(), *line_num_bytes);

        /* parse the request line */
        auto request_line { http::parse_request_line(
                std::string_view(buffer_bytes.data(), *line_num_bytes))
        };
        if (!request_line) { return std::unexpected(request_line.error()); }

        /* read each field line */
        http::FieldLines field_lines;
        while (true)
        {
            auto field_num_bytes {
                readline(connection.get_file_descriptor(), buffer,
                    buffer_bytes.data())            };
            if (!field_num_bytes) { return std::unexpected(field_num_bytes.error()); }
            field_num_bytes = trim_crlf(buffer_bytes.data(), *field_num_bytes);

            if (*field_num_bytes == 0) break; /* end of headers */

            const auto field_line { http::parse_field_line(
                std::string_view(buffer_bytes.data(), *field_num_bytes)) };

            if (!field_line) { return std::unexpected(field_line.error()); }

            field_lines.emplace_back(*field_line);
        }

        /* build request and return */
        http::Request request;
        request.request_line = std::move(*request_line);
        request.field_lines = std::move(field_lines);

        return std::make_unique<http::Request>(std::move(request));
    }

    /**
     * gets the message and serializes it to a std::string
     *
     * @param message the message to be sent to the client
     * @param connection the connection to write to
     */
    inline void send_response(const http::Response& message,
        Connection& connection)
    {
        auto bytes { serialize(message) };
        write(connection.get_file_descriptor(), bytes.data(), bytes.size());
    }

    /**
     * this function will take in a request then create a response or drop it
     * based on its contents.
     *
     * @param request the request to be processed
     * @param request_command
     */
    inline void process_request(std::unique_ptr<http::Request> request,
        const std::function<
            void(const http::Response&, Connection&)
        >& request_command, std::filesystem::path& root,
        Connection& connection)
    {
        /* get the response */
        std::expected<http::Response, http::HttpError> response;
        switch (request->request_line.method)
        {
        case http::Method::GET:
            response = build_get(std::move(request), root);
            break;
        default:
            response = http_error(
                http::StatusCode::Not_Implemented, "method not supported");
        }

        request_command(response ? *response : error_response(response.error()),
            connection);
    }
}
