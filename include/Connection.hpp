//
// Created by Deakin Simpson on 20/11/2026.
//

#pragma once
#include <sys/socket.h>
#include "SocketUtils.hpp"
#include "Socket.hpp"
#include <memory>
#include <string>
#include <utility>
#include <vector>
#include <expected>

namespace http_server
{
    struct ConnectionInfo
    {
        socklen_t                       length                  {};
        sockaddr_storage                address                 {};
        char                            hostname[MAX_LINE]      {};
        char                            port[MAX_LINE]          {};
        int                             file_descriptor         {};
        IOData                          buffer_data             {};
    };

    class Connection
    {
        ConnectionInfo client_info_;
    public:
        Connection();

        void accept(const Socket& socket);
        void print_client_socket() const;
        void close() const;
        void write(char* buffer, std::size_t buffer_size) const;
        std::expected<std::size_t, http::ConnectionError> read_line(
            Buffer& output_buffer);
    };
}