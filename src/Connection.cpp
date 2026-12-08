//
// Created by Deakin Simpson on 20/11/2026.
//

#include "../include/Connection.hpp"
#include "SocketUtils.hpp"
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
    void Connection::accept(const FileDescriptor& socket)
    {
        length = sizeof(address);

        /* accept the connection */
        const auto file_descriptor = system_error_handle(
            ::accept, "accept failed",
            socket.file_descriptor_,
            reinterpret_cast<sockaddr*>(&address),
            &length);
        
        /* initialize io for reading */
        file_descriptor_.emplace(file_descriptor);

        /* get the clients info */
        system_error_handle(getnameinfo, "getnameinfo failed",
            reinterpret_cast<sockaddr*>(&address),
            length, hostname, MAX_LINE, port,
            MAX_LINE, 0);
    }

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
