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
}
