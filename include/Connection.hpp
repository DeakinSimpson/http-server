//
// Created by Deakin Simpson on 20/11/2026.
//

#pragma once
#include <sys/socket.h>
#include "SocketUtils.hpp"
#include "Socket.hpp"
#include "FileDescriptor.hpp"
#include <memory>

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

        void accept(const Socket& socket);
        void print_client_socket() const;
        void close();
        auto get_file_descriptor()
        {
            return std::make_unique<FileDescriptor>(*file_descriptor_);
        }
    };
}