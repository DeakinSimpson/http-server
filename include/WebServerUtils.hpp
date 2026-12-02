//
// Created by Deakin Simpson on 28/11/2026.
//

#pragma once
#include <filesystem>

namespace http_server
{
    static std::filesystem::path build_relative_path(std::filesystem::path root,
        std::filesystem::path relative_path)
    {
        /* if client is requesting root server index.html */
        if (relative_path == "/")
        {
            relative_path = relative_path / "index.html";
        }

        return root / relative_path.relative_path();
    }

    static std::expected<std::vector<std::byte>, http::ConnectionError>
    read_file_bytes(std::filesystem::path file_path)
    {
        /* read file */
        std::ifstream file{file_path, std::ios::binary};

        if (!file.good())
        {
            return std::unexpected(http::ConnectionError::ReadError);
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
    static std::string serialize(const http::Response& message)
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

    static std::expected<http::Response, http::HttpError> build_get(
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

    static std::expected<std::unique_ptr<http::Request>, http::RequestError>
    get_request(Connection& connection)
    {
        Buffer buffer;

        /* read in request_line */
        const auto line_num_bytes { connection.read_line(buffer) };
        if (!line_num_bytes) { return std::unexpected(line_num_bytes.error()); }

        /* parse the request line */
        auto request_line { http::parse_request_line(
                std::string_view(buffer.data(), *line_num_bytes))
        };

        /* read each field line */
        http::FieldLines field_lines;
        while (true)
        {
            const auto field_num_bytes { connection.read_line(buffer) };
            if (!field_num_bytes) { return std::unexpected(field_num_bytes.error()); }

            if (*field_num_bytes == 0) break; /* end of headers */

            const auto field_line { http::parse_field_line(
                std::string_view(buffer.data(), *field_num_bytes)) };

            if (!field_line) { return std::unexpected(field_line.error()); }

            field_lines.emplace_back(*field_line);
        }

        /* build request and return */
        http::Request request;
        request.request_line = std::move(*request_line);
        request.field_lines = std::move(field_lines);

        return std::make_unique<http::Request>(std::move(request));
    }
}
