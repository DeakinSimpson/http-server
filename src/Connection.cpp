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
        client_info_.file_descriptor = system_error_handle(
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
    std::expected<std::size_t, ConnectionError> Connection::read_line()
    {
        auto num_bytes { io_readline(client_info_.buffer_data,
            client_info_.buffer.data(), MAX_LINE) };

        if (!num_bytes.has_value())
        {
            return std::unexpected(num_bytes.error());
        }

        return trim_crlf(client_info_.buffer.data(), *num_bytes);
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

    /**
     * prints the Connections buffer (this is not the buffer of the socket)
     */
    void Connection::print_buffer() const
    {
        std::cout << client_info_.buffer.data() << std::endl;
    }

    /**
     * reads line from the socket, then converts the line into a RequestLine
     *
     * @return request line, if the request_line read was valid
     */
    std::expected<http::RequestLine, RequestError> Connection::get_request_line()
    {
        /* read the request line into the buffer */
        auto line_bytes { read_line() };

        if (!line_bytes.has_value())
        {
            return std::unexpected(line_bytes.error());
        }

        /* use a string_view to represent the buffer */
        std::string_view buffer_sv(client_info_.buffer.data(),
            client_info_.buffer.size());

        const auto elements { get_buffer_elements(buffer_sv, *line_bytes) };

        /* if request line has more then 3 elements, drop */
        if (elements.size() != 3)
        {
            return http_error(http::StatusCode::Bad_Request, "malformed headers");
        }

        /* get the method from the first element */
        const auto method { parse_method(elements[0]) };

        /* was the method given a valid method? */
        if (!method.has_value())
        {
            return http_error(http::StatusCode::Not_Implemented, "Unknown Method");
        }

        /* return the http::RequestLine */
        return http::RequestLine {
            method.value(),
            std::string(elements[1]),
            std::string(elements[2])
        };
    }

    /**
     * returns the fields from the http request. If there are any errors,
     * return std::nullopt
     *
     * @return optionally a vector of field-name : field-value pairs
     */
    std::expected<std::vector<std::pair<std::string, std::string>>, RequestError>
    Connection::get_field_lines()
    {
        std::vector<std::pair<std::string, std::string>> result;

        while (true)
        {
            const auto line_bytes { read_line() };

            if (!line_bytes.has_value())
            {
                return std::unexpected(line_bytes.error());
            }

            if (*line_bytes == 0) break; /* end of headers */

            std::string_view line(client_info_.buffer.data(), *line_bytes);

            const auto colon { line.find(':') };

            /* if unable to find colon, or no field-name */
            if (colon == std::string_view::npos || colon == 0)
            {
                return http_error(http::StatusCode::Bad_Request, "malformed header");
            }

            /* get the field-name (everything before colon) */
            std::string_view field_name { line.substr(0, colon) };

            /* if field_name contains whitespaces, error */
            if (field_name.find_first_of(" \t") != std::string_view::npos)
            {
                return http_error(http::StatusCode::Bad_Request, "malformed header");
            }

            /* get value after the name */
            std::string_view value { line.substr(colon + 1) };

            /* find first character that is not whitespace */
            const auto first { value.find_first_not_of(" \t") };

            /* find the last character that is not a whitespace */
            const auto last  { value.find_last_not_of(" \t") };

            /* if the first value is end of string, return empty */
            value = (first == std::string_view::npos) ? std::string_view{}
                : value.substr(first, last - first + 1);

            /* emplace the pair into the vector */
            result.emplace_back(std::string(field_name), std::string(value));
        }

        return result;
    }

    /**
     * if the message has an error then the the pointer will point to a
     * std::nullopt
     *
     * @return a pointer to an optional message
     */
    std::expected<std::unique_ptr<http::Message>, RequestError>
    Connection::get_request()
    {
        const auto request_line { get_request_line() };
        if (!request_line.has_value())
        {
            return std::unexpected(request_line.error());
        }

        const auto fields { get_field_lines() };
        if (!fields.has_value())
        {
            return std::unexpected(fields.error());
        }

        http::Message message;
        message.start_line = std::move(*request_line);
        message.field_lines = std::move(*fields);

        /* TODO: add body reading */

        return std::make_unique<http::Message>(std::move(message));
    }

    void Connection::write(char* buffer, const std::size_t buffer_size) const
    {
        io_write(client_info_.file_descriptor, buffer, buffer_size);
    }
}
