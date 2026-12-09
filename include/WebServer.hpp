//
// Created by Deakin Simpson on 20/11/2026.
//

#pragma once
#include "Connection.hpp"
#include "SocketUtils.hpp"
#include "HTTP.hpp"
#include <filesystem>

namespace http_server
{
    class WebServer
    {
        FileDescriptor socket_;
        Connection connection_ {};
        std::filesystem::path root_ {};
    public:
        explicit WebServer(const char* port, std::filesystem::path root_path)
            : socket_{ open_listen_fd(port) }, root_ { std::move(root_path) }
        {
            if (socket_.file_descriptor_ == -1)
            {
                throw std::runtime_error("socket fd failed to open");
            }
        }

        void start();
        void process_request(std::unique_ptr<http::Request> request,
            const std::function<void(const http::Response&, Connection&)>&);
    };
}
