//
// Created by Deakin Simpson on 18/12/2026.
//

#include "SocketUtils.hpp"

namespace http_server
{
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

    inline int open_listen_fd(const char* port)
    {
        addrinfo                        hints {};
        addrinfo*                       addr_list;
        addrinfo*                       address;
        int                             listen_fd;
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
                listen_fd = system_error_handle(
                    &socket,
                    "socket failed",
                    address->ai_family,
                    address->ai_socktype,
                    address->ai_protocol
                    );
            }
            catch (const std::system_error& e)
            {
                std::cerr << e.what() << '\n';
                continue;
            }

            /* remove "Adress already in use" error from bind */
            system_error_handle(setsockopt, "setsockopt failed",
                listen_fd, SOL_SOCKET, SO_REUSEADDR, &opt_val, sizeof(int));

            /* bind the file descriptor to the address */
            if (bind(listen_fd, address->ai_addr, address->ai_addrlen) == 0)
            {
                /* successfully bind*/
                print_addrinfo(address);
                break;
            }

            /* if bind fails, close descriptor and try next */
            std::cerr << "bind failed: " << strerror(errno) << '\n';
        }

        /* clean up */
        freeaddrinfo(addr_list);
        addr_list = nullptr;

        /* no address worked */
        if (!address)
        {
            return -1;
        }

        /* set the port to list, ready to accept connection requests */
        if (listen(listen_fd, BACKLOG_SIZE) < 0)
        {
            ::close(listen_fd);
            return -1;
        }

        return listen_fd;
    }
}