//
// Created by Deakin Simpson on 17/12/2026.
//

#pragma once
#include <iostream>
#include <sys/epoll.h>
#include <unordered_map>
#include <fcntl.h>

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
        Poller(const std::size_t
            connection_reserve_capacity = DEFAULT_CONNECTION_CAPACITY)
            : epoll_fd_ { epoll_create1(0) /* 0 - no flags */ }
        {
            connections_.reserve(connection_reserve_capacity);
        }

        /* TODO: change to return something different */
        void add(const int fd)
        {
            /* check that the fd isnt already in the list */
            if (connections_.contains(fd))
            {
                std::string_view error_msg { "Poller already contains fd" };
                std::cerr <<  error_msg << std::endl;
                throw std::runtime_error(std::string(error_msg));
            }

            /* check if the fd is valid */
            if (fd == -1 || fcntl(fd, F_GETFD) == -1)
            {
                std::string_view error_msg { "Cant add bad fd to Poller" };
                std::cerr << error_msg << fd << std::endl;
                throw std::runtime_error(std::string(error_msg));
            }

            epoll_event ev;
            ev.events = EPOLLIN | EPOLLOUT;
            ev.data.fd = fd;

            /* add to epoll */
            const auto res { epoll_ctl(epoll_fd_, EPOLL_CTL_ADD,
                fd, &ev) };

            if (res < 0)
            {
                std::string_view error_msg { "failed to add fd to epoll" };
                std::cerr << error_msg << std::endl;
                throw std::runtime_error(std::string(error_msg));
            }

            /* add fd and connection to connections */
            connections_.insert({fd, Connection{ fd }});
        }
    };
}