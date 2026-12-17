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
    void Connection::print_client_socket() const
    {
        std::cout << "Accepted Connection from (" << hostname;
        std::cout << ", " << port << ")" << '\n';
    }
}
