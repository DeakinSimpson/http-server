//
// Created by Deakin Simpson on 20/11/2026.
//

#pragma once
#include <iostream>
#include <netdb.h>
#include <unistd.h>
#include <algorithm>
#include <cerrno>
#include <cstring>
#include <expected>
#include "HTTP.hpp"
#include "FileDescriptor.hpp"

namespace http_server
{
    /**
     * this function trims the \r\n (crlf) from the end of the bugger
     *
     * @param buffer the buffer that will be trimmed
     * @param length the length of the bytes in the buffer
     * @return the new length of bytes in the buffer
     */
    inline std::size_t trim_crlf(char* buffer, size_t length)
    {
        /* remove /r/n from the end of the http line */
        while (length > 0 && (buffer[length - 1] == '\n'
            || buffer[length - 1] == '\r'))
        {
            buffer[--length] = '\0';
        }

        /* return the new length of the buffer */
        return length;
    }

    /**
     * this function handles the getnameinfo function by adding exception
     * checking around it.
     *
     * @param socket_address client socket address that will read
     * @param socket_address_length the length of the socket address
     * @param host the host output
     * @param host_length the max host name output
     * @param service the service (port) output
     * @param service_length the max length of the output
     * @param flags any flags that will be set
     */
    inline void getnameinfo_safe(
        const sockaddr*     socket_address,
        socklen_t           socket_address_length,
        char*               host,                   size_t host_length,
        char*               service,                size_t service_length,
        int                 flags)
    {
        http::system_error_handle(getnameinfo, "getnameinfo failed",
            socket_address, socket_address_length, host, host_length, service,
            service_length, flags);
    }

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
                                 const addrinfo* hints, addrinfo** result)
    {
        if (const int status = getaddrinfo(host, service, hints, result);
            status != 0)
        {
            std::cerr << "getaddrinfo failed: "
                      << gai_strerror(status) << '\n';

            throw std::runtime_error("getaddrinfo failed");
        }
    }

    /**
     * this function is a wrapper for setsockopt but handles errors
     */
    inline void setsockopt_safe(int socket, int level, int option_name,
                                const void *option_value, socklen_t option_len)
    {
        http::system_error_handle(setsockopt, "setsockopt failed",
            socket, level, option_name, option_value, option_len);
    }

    /**
     * calls freeaddrinfo and sets the pointer to a nullptr so it is not accessed
     * again later.
     *
     * @param addr_info the addressinfo that will be freed
     */
    inline void freeaddrinfo_safe(addrinfo* addr_info)
    {
        freeaddrinfo(addr_info);
        addr_info = nullptr;
    }

    /**
     * prints the host and the socket of the addrinfo
     *
     * @param addr_info the addrinfo that will be printed
     */
    inline void print_addrinfo(const addrinfo* addr_info)
    {
        char host[NI_MAXHOST];
        char service[NI_MAXSERV];

        if (getnameinfo(addr_info->ai_addr, addr_info->ai_addrlen,
            host, sizeof(host), service, sizeof(service),
            NI_NUMERICHOST | NI_NUMERICSERV) == 0)
        {
            std::cout << "listening on [" << host << "]:" << service;
            std::cout << "(family: " <<
                ((addr_info->ai_family == AF_INET6) ? "IPv6" : "IPv4")
                << ")\n";
        }
    }

    /**
     * binds to the socket and to the file_descriptor
     *
     * @param listen_fd the fd that will be listening
     * @param address the address that will be bound to (the hosts addr)
     * @return true if the bind is successfull
     */
    inline bool bind_safe(int listen_fd, const addrinfo* address)
    {
        if (bind(listen_fd, address->ai_addr, address->ai_addrlen) == 0)
        {
            return true;
        }

        std::cerr << "bind failed: " << strerror(errno) << '\n';
        return false;
    }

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
    inline FileDescriptor open_listen_fd(const char* port)
    {
        addrinfo                        hints {};
        addrinfo*                       addr_list;
        addrinfo*                       address;
        std::optional<FileDescriptor>   listen_fd;
        int                             opt_val { 1 };

        /* set the hits to use for getting the address */
        hints.ai_family = AF_UNSPEC;                /* allow IPv4 & IPv6 */
        hints.ai_socktype = SOCK_STREAM;            /* accept connections */
        hints.ai_flags = AI_PASSIVE;                /* on any IP addr */
        hints.ai_flags |= AI_NUMERICSERV;           /* using port num */

        /* get the list of addresses */
        getaddrinfo_safe(nullptr, port, &hints, &addr_list);

        /* go over each item in the linked list until the fd binds */
        for (address = addr_list; address != nullptr;
            address = address->ai_next)
        {
            /* create socket descriptor */
            try
            {
                listen_fd = FileDescriptor{ http::system_error_handle(
                    &socket,
                    "socket failed",
                    address->ai_family,
                    address->ai_socktype,
                    address->ai_protocol
                    )};
            }
            catch (const std::system_error& e)
            {
                std::cerr << e.what() << '\n';
                continue;
            }

            /* remove "Adress already in use" error from bind */
            setsockopt_safe(listen_fd->file_descriptor_,
                SOL_SOCKET,
                SO_REUSEADDR,
                &opt_val,
                sizeof(int));

            /* bind the file descriptor to the address */
            if (bind_safe(listen_fd->file_descriptor_, address))
            {
                /* successfully bind*/
                print_addrinfo(address);
                break;
            }

            /* if bind fails, close descriptor and try next */
            listen_fd.reset();
        }

        /* clean up */
        freeaddrinfo_safe(addr_list);

        /* no address worked */
        if (!address)
        {
            return FileDescriptor{-1};
        }

        /* set the port to list, ready to accept connection requests */
        if (listen(listen_fd->file_descriptor_, BACKLOG_SIZE) < 0)
        {
            listen_fd.reset();
            return FileDescriptor{-1};
        }

        return *listen_fd;
    }

    inline http::Response error_response(const http::HttpError& error)
    {
        std::cerr << "http error: " << error.detail << std::endl;
        const auto code { http::code(error.status) };
        const auto detail { error.detail };
        const std::string json_body {
            std::format(R"({{"status":{},"error":"{}"}})", code, detail)
        };

        http::Response message {};
        message.status_line = http::StatusLine{ "HTTP/1.1", error.status, detail };
        message.field_lines = { {"Content-Type", "application/json"} };

        /* move the json body to the message body */
        const auto* p { reinterpret_cast<const std::byte*>(json_body.data()) };
        message.body.assign(p, p + json_body.size());

        return message;
    }
}
