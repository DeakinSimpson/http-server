//
// Created by Deakin Simpson on 5/12/2026.
//

#pragma once
#include <optional>
#include <string_view>

#include "Buffer.hpp"
#include "FileDescriptor.hpp"
namespace tests
{
    class FileDescriptorTest
    {
        int             file_descriptors_[2] {};
        Buffer          buffer_ {};
        std::optional<FileDescriptor>  read_fd_;
        std::optional<FileDescriptor> write_fd_;

    public:
        FileDescriptorTest()
        {
            ::pipe(file_descriptors_);
            read_fd_.emplace(file_descriptors_[0]);
            write_fd_.emplace(file_descriptors_[1]);
        }

        void close_write_fd() const
        {
            ::close(write_fd_->file_descriptor_);
        }
        void send(std::string_view msg)
        {
            ::write(write_fd_->file_descriptor_, msg.data(), msg.size());
        }
        FileDescriptor& get_read_fd() { return *read_fd_; }
        FileDescriptor& get_write_fd() { return *write_fd_; }
        Buffer& get_buffer() { return buffer_; }
    };
}
