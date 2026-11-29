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
}
