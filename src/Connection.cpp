//
// Created by Deakin Simpson on 20/11/2026.
//

#include "../include/Connection.hpp"
#include "SocketUtils.hpp"
#include "SystemUtils.hpp"

namespace http_server
{
    /**
     * closes the Connections file descriptor
     */
    void Connection::close()
    {
        file_descriptor_.reset();
    }

    /**
     * prints the clients socket data, this is retrieved when connection is
     * accepted in Connection::accept.
     */
    void Connection::print_client_socket()
    {
        sockaddr_storage address {};
        socklen_t        length  { sizeof(address) };
        system_error_handle(getpeername, "getpeername failed",
            file_descriptor_->file_descriptor_,
            reinterpret_cast<sockaddr*>(&address),
            &length);

        char hostname[MAX_LINE] {};
        char port[MAX_LINE]     {};
        system_error_handle(getnameinfo, "getnameinfo failed",
            reinterpret_cast<sockaddr*>(&address),
            length, hostname, MAX_LINE, port,
            MAX_LINE, 0);

        std::cout << "Accepted Connection from (" << hostname;
        std::cout << ", " << port << ")" << '\n';
    }
}
