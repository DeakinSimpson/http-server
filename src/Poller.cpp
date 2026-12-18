//
// Created by Deakin Simpson on 17/12/2026.
//

#include "../include/Poller.hpp"
static std::size_t DEFAULT_CONNECTION_CAPACITY { 1024 };

http_server::Poller::Poller(const std::size_t
    connection_reserve_capacity = DEFAULT_CONNECTION_CAPACITY)
{
    epoll_fd_ = epoll_create1(0); /* 0 - no flags */
    if (epoll_fd_ < 0)
    {
        throw std::runtime_error(
            "Poller::Poller: unable to create epoll"
        );
    }

    connections_.reserve(connection_reserve_capacity);
}

http_server::Poller::~Poller()
{
    if (epoll_fd_ != -1)
    {
        close(epoll_fd_);
    }
}

bool http_server::Poller::insert(const int fd)
{
    /* check if the fd is valid */
    if (fd < 0)
    {
        std::cerr << "Poller::add: bad fd\n";
        return false;
    }

    /* try to insert into connectinos */
    const auto [it, inserted] { connections_.try_emplace(fd, fd) };
    if (!inserted)
    {
        std::cerr << "Poller::add: fd already added\n";
        return false;
    }

    epoll_event ev;
    ev.events = EPOLLIN;
    ev.data.fd = fd;

    if (epoll_ctl(epoll_fd_, EPOLL_CTL_ADD, fd, &ev) == -1)
    {
        const int err { errno };
        connections_.erase(it);
        std::cerr << "Poller::add: failed to add to epoll\n";
        return false;
    }

    return true;
}

bool http_server::Poller::remove(const int fd)
{
    const auto it { connections_.find(fd) };
    if (it == connections_.end())
        return false;

    const auto res { epoll_ctl(epoll_fd_, EPOLL_CTL_DEL, fd, nullptr) };
    connections_.erase(it);

    return res == 0;
}