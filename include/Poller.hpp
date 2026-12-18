//
// Created by Deakin Simpson on 17/12/2026.
//

#pragma once
#include <iostream>
#include <sys/epoll.h>
#include <unordered_map>

#include "Connection.hpp"

static std::size_t DEFAULT_CONNECTION_CAPACITY { 1024 };

namespace http_server
{
    class Poller
    {
        /* unordered set of fd and connection */
        using Connections = std::unordered_map<int, Connection>;

        int epoll_fd_ {};
        Connections connections_ {};
    public:
        Poller(const std::size_t connection_reserve_capacity = DEFAULT_CONNECTION_CAPACITY);
        ~Poller();

        bool insert(const int fd);
        bool remove(const int fd);
    };
}