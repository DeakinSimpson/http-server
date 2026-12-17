//
// Created by Deakin Simpson on 2/12/2026.
//

#pragma once
#include <unistd.h>
#include <utility>

/* default variables */
inline constexpr int MAX_LINE { 8192 }; /* 8kb */

/* struct that represents a fd */
struct FileDescriptor
{
    int file_descriptor_ {};

    explicit FileDescriptor(const int file_descriptor)
        : file_descriptor_ { file_descriptor }
    {  }

    FileDescriptor(const FileDescriptor&) = delete;
    FileDescriptor& operator=(const FileDescriptor&) = delete;

    /* swaps fd and sets other to -1 (invalid) */
    FileDescriptor(FileDescriptor&& other) noexcept
        : file_descriptor_ { std::exchange(other.file_descriptor_, -1) }
    {  }

    /* lvalue copy assignment */
    FileDescriptor& operator=(FileDescriptor&& other) noexcept
    {
        if (this != &other)
        {
            /* close the current fd */
            if (file_descriptor_ >= 0) { ::close(file_descriptor_); }

            /* take the other file descriptor and then set other to -1 */
            file_descriptor_ = std::exchange(other.file_descriptor_, -1);
        }

        return *this;
    }

    ~FileDescriptor()
    {
        if (file_descriptor_ >= 0) { ::close(file_descriptor_); }
    }
};