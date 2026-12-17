//
// Created by Deakin Simpson on 17/12/2026.
//

#pragma once
#include <netdb.h>
#include <bits/socket.h>

#include "FileDescriptor.hpp"
#include "SystemUtils.hpp"

namespace http_server
{
    /**
     * accepts incoming connections from the supplied socket and stores the file
     * descriptor. performs getnameinfo_safe to get the host and the port.
     * prepares the io (socket) for reading via io_init.
     *
     * @param socket the socket that will accept the connection
     */
    inline int accept(const FileDescriptor& socket)
    {
        /* accept the connection */
        return system_error_handle(
            ::accept, "accept failed",
            socket.file_descriptor_,
            nullptr,
            nullptr);
    }
}