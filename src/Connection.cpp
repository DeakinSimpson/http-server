//
// Created by Deakin Simpson on 20/11/2026.
//

#include "../include/Connection.hpp"
#include "ConnectionUtils.hpp"
#include "../include/Socket.hpp"

namespace http_server
{
    Connection::Connection()
    {
    }

    /**
     * accepts incoming connections from the supplied socket and stores the file
     * descriptor. performs getnameinfo_safe to get the host and the port.
     * prepares the io (socket) for reading via io_init.
     *
     * @param socket the socket that will accept the connection
     */
    void Connection::accept(const Socket& socket)
    {
        client_info_.length = sizeof(client_info_.address);

        /* accept the connection */
        client_info_.file_descriptor = http::system_error_handle(
            ::accept, "accept failed",
            socket.get_file_descriptor(),
            reinterpret_cast<sockaddr*>(&client_info_.address),
            &client_info_.length);

        /* get the clients info */
        getnameinfo_safe(reinterpret_cast<sockaddr*>(&client_info_.address),
            client_info_.length, client_info_.hostname, MAX_LINE,
            client_info_.port, MAX_LINE, 0);

        /* initialize io for reading */
        io_init(client_info_.buffer_data, client_info_.file_descriptor);
    }

    /**
     * reads line sockets buffer and stores it in client_info_.buffer.
     *
     * if there is an error reading the sockets buffer, throw std::runtime_error
     *
     * if the line is the EOF, return -1, as this is std::size_t this will cause
     * underflow, but as the buffers max size is 32kb, we can safely assume that
     * the numeric limits will never be reached.
     *
     * then the function will trim the crlf \r\n from the end of the line
     *
     * @return the number of bytes in the line after trimming \r\n
     */
    std::expected<std::size_t, http::ConnectionError> Connection::read_line(
        Buffer& output_buffer)
    {
        auto num_bytes { io_readline(client_info_.buffer_data,
            output_buffer.data(), MAX_LINE) };

        if (!num_bytes.has_value())
        {
            return std::unexpected(num_bytes.error());
        }

        return trim_crlf(output_buffer.data(), *num_bytes);
    }

    /**
     * closes the Connections file descriptor
     */
    void Connection::close() const
    {
        close_safe(client_info_.file_descriptor);
    }

    /**
     * prints the clients socket data, this is retrieved when connection is
     * accepted in Connection::accept.
     */
    void Connection::print_client_socket() const
    {
        std::cout << "Accepted Connection from (" << client_info_.hostname;
        std::cout << ", " << client_info_.port << ")" << '\n';
    }

    void Connection::write(char* buffer, const std::size_t buffer_size) const
    {
        io_write(client_info_.file_descriptor, buffer, buffer_size);
    }
}
