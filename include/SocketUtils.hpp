//
// Created by Deakin Simpson on 20/11/2026.
//

#pragma once
#include <iostream>
#include <netdb.h>
#include <unistd.h>
#include <cerrno>
#include "SystemUtils.hpp"

namespace http_server
{
    inline constexpr int BACKLOG_SIZE { 1024 };

    /**
     * this function is primarily used for getting the sockets information,
     * when nullptr is passed into host, the information will be grabbed for
     * the servers own socket and can be used to open the file descriptor.
     *
     * @param host the host that getaddrinfo
     * @param service the port that will be used in getaddrinfo
     * @param hints any hints that will be used when getting the addrinfo
     * @param result where the result will be stored
     */
    inline void getaddrinfo_safe(const char* host, const char* service,
                                 const addrinfo* hints, addrinfo** result);

    /**
     * prints the host and the socket of the addrinfo
     *
     * @param addr_info the addrinfo that will be printed
     */
    inline void print_addrinfo(const addrinfo* addr_info);

    /**
     * this function gets the addrinfo of the host machine, this will likely be
     * a list of available addrinfos,
     *
     * the function then walks the list, making attempts to open a file descriptor
     * on the socket using socket(), if there are any errors, log then walk to
     * next addrinfo in list.
     *
     * the function then sets the socket options and attempts to bind to the
     * sockets file descriptor. if this fails, the function will close the file
     * descriptor and try the next in the list.
     *
     * the function then sets the socket/file descriptor to listen on the port
     *
     * if anything fails, return -1
     *
     * @param port the port that the file descriptor will be listening on
     * @return the file desciptor, -1 if fails
     */
    inline int open_listen_fd(const char* port);
}
