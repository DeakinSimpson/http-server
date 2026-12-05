//
// Created by Deakin Simpson on 5/12/2026.
//

#pragma once
#include <optional>
#include <string_view>

#include "Buffer.hpp"
#include "FileDescriptor.hpp"

class FileDescriptorTest
{
    int             file_descriptors_[2] {};
    Buffer          buffer_ {};
    std::optional<FileDescriptor>  read_fd_;

public:
    FileDescriptorTest()
    {
        ::pipe(file_descriptors_);
        read_fd_.emplace(file_descriptors_[0]);
    }

    void close_write_fd() const
    {
        ::close(file_descriptors_[1]);
    }
    void send(std::string_view msg)
    {
        ::write(file_descriptors_[1], msg.data(), msg.size());
    }
    FileDescriptor& get_read_fd() { return *read_fd_; }
    Buffer& get_buffer() { return buffer_; }
};
