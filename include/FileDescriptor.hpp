//
// Created by Deakin Simpson on 2/12/2026.
//

#pragma once
#include <unistd.h>

/* default variables */
inline constexpr int BACKLOG_SIZE { 1024 };
inline constexpr int MAX_LINE { 8192 }; /* 8kb */

/* struct that represents a fd */
struct FileDescriptor
{
    int     file_descriptor_     {};

    explicit FileDescriptor(const int file_descriptor)
        : file_descriptor_ { file_descriptor }
    {  }

    FileDescriptor(const FileDescriptor&) = delete;
    FileDescriptor& operator=(const FileDescriptor&) = delete;

    ~FileDescriptor()
    {
        if (file_descriptor_ >= 0) { ::close(file_descriptor_); }
    }
};