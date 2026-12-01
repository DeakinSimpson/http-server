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

    static std::expected<std::vector<std::byte>, ConnectionError>
    read_file_bytes(std::filesystem::path file_path)
    {
        /* read file */
        std::ifstream file{file_path, std::ios::binary};

        if (!file.good())
        {
            return std::unexpected(ConnectionError::ReadError);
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
    static std::string serialize(const http::Message& message)
    {
        const auto& line { std::get<http::StatusLine>(message.start_line) };
        const auto code { http::code(line.status_code) };
        const auto detail { http::reason_phrase(line.status_code) };

        /* create status line */
        std::string out { std::format("{} {} {}\r\n", line.version, code, detail) };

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

    static std::expected<http::Message, HttpError> build_get(
    std::unique_ptr<http::Message> request, const std::filesystem::path& root)
    {
        /* create response start_line */
        http::Message response {};
        response.start_line = http::StatusLine{
            "HTTP/1.1", http::StatusCode::Ok, "OK"
        };

        const auto filepath { build_relative_path(root,
            std::get<http::RequestLine>(request->start_line).target) };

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
}
