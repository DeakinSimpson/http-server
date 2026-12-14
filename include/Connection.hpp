//
// Created by Deakin Simpson on 20/11/2026.
//

#pragma once
#include <optional>
#include <sys/socket.h>
#include "FileDescriptor.hpp"

namespace http_server
{
    class Connection
    {
        socklen_t                       length                  {};
        sockaddr_storage                address                 {};
        char                            hostname[MAX_LINE]      {};
        char                            port[MAX_LINE]          {};
        std::optional<FileDescriptor>   file_descriptor_;
    public:
        Connection() = default;
        explicit Connection(int fd) { file_descriptor_.emplace(fd); }

        void accept(const FileDescriptor& socket);
        void print_client_socket() const;
        void close();
        FileDescriptor& get_file_descriptor()
        {
            return *file_descriptor_;
        }
    };
}