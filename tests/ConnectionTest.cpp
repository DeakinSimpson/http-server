//
// Created by Deakin Simpson on 1/12/2026.
//

#include <unistd.h>
#include <netinet/in.h>
#include <sys/socket.h>

/* connects client to listening socket via 127.0.0.1 (loopback) */
static int connect_to(int listen_fd)
{
    /* get the socket of the listen_fd */
    sockaddr_storage addr {};
    socklen_t len { sizeof(addr) };
    ::getsockname(listen_fd, reinterpret_cast<sockaddr*>(&addr), &len);

    /* tbh i am completly confused about this, however for some reason IPv6
     * and IPv4 have differnt ways to handle the sockaddr because of the
     * difference in length */
    if (addr.ss_family == AF_INET6)
    {
        reinterpret_cast<sockaddr_in6*>(&addr)->sin6_addr = in6addr_loopback;
    }
    else
    {
        reinterpret_cast<sockaddr_in*>(&addr)->sin_addr.s_addr =
            htonl(INADDR_LOOPBACK);
    }

    /* bind the fd to the socket */
    const int fd { ::socket(addr.ss_family, SOCK_STREAM, 0) };

    /* connect the fd to the socket ( close if fail ) */
    if ( fd >= 0 && ::connect(fd, reinterpret_cast<sockaddr*>(&addr), len) != 0)
    {
        ::close(fd);
        return -1;
    }

    return fd;
}