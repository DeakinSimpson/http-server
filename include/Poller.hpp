//
// Created by Deakin Simpson on 17/12/2026.
//

#pragma once
#include <iostream>
#include <sys/epoll.h>
#include <unordered_map>

#include "Connection.hpp"
#include "ErrorUtil.hpp"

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
        Poller(const std::size_t
            connection_reserve_capacity = DEFAULT_CONNECTION_CAPACITY)
            : epoll_fd_ { epoll_create1(0) /* 0 - no flags */ }
        {
            connections_.reserve(connection_reserve_capacity);
        }

        ~Poller()
        {
            if (epoll_fd_ != -1)
            {
                close(epoll_fd_);
            }
        }

        /* TODO: change to return something different */
        void add(const int fd)
        {
            /* check that the fd isnt already in the list */
            if (connections_.contains(fd))
                cerr_throw<std::runtime_error>("Poller already contains fd");

            /* check if the fd is valid */
            if (fd == -1)
                cerr_throw<std::runtime_error>("Cant add bad fd to Poller");

            epoll_event ev;
            ev.events = EPOLLIN;
            ev.data.fd = fd;

            /* add to epoll */
            const auto res { epoll_ctl(epoll_fd_, EPOLL_CTL_ADD,
                fd, &ev) };

            if (res < 0)
                cerr_throw<std::runtime_error>("failed to add fd to epoll");

            /* add fd and connection to connections */
            connections_.insert({fd, Connection{ fd }});
        }

        bool remove(const int fd)
        {
            const auto it { connections_.find(fd) };
            if (it == connections_.end()) { return false; }
            connections_.erase(fd);

            const auto res { epoll_ctl(epoll_fd_, EPOLL_CTL_DEL, fd, nullptr) };
            connections_.erase(it);

            return res == 0;
        }
    };
}