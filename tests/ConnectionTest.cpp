//
// Created by Deakin Simpson on 1/12/2026.
//

#include <unistd.h>
#include <netinet/in.h>
#include <sys/socket.h>

#include "Connection.hpp"
#include "ConnectionUtils.hpp"
#include "FileDescriptor.hpp"
#include "FileDescriptorTest.hpp"
#include "SocketUtils.hpp"
#include "gtest/gtest.h"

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

    /* create client socket */
    const int fd { ::socket(addr.ss_family, SOCK_STREAM, 0) };

    /* connect the fd to the socket ( close if fail ) */
    if ( fd >= 0 && ::connect(fd, reinterpret_cast<sockaddr*>(&addr), len) != 0)
    {
        ::close(fd);
        return -1;
    }

    return fd;
}

TEST(accept, gives_working_socket)
{
    /* open fd on loopback */
    FileDescriptor listener { http_server::open_listen_fd("0") };
    ASSERT_GE(listener.file_descriptor_, 0);

    /* create lister fd that is set to the listeners fd */
    FileDescriptor client { connect_to(listener.file_descriptor_) };
    ASSERT_GE(client.file_descriptor_, 0);

    int fd { -1 };
    ASSERT_NO_THROW(fd = http_server::accept(listener));
    http_server::Connection connection { fd };

    ASSERT_EQ(::write(client.file_descriptor_, "ping", 4), 4);
    char buf[4] {};
    ASSERT_EQ(::read(connection.get_file_descriptor().file_descriptor_,
        buf, 4), 4);

    EXPECT_EQ(std::string_view(buf, 4), "ping");
}

TEST(accept, throws_on_bad_socket)
{
    tests::FileDescriptorTest fds {};
    http_server::Connection connection;
    EXPECT_THROW(http_server::accept(fds.get_read_fd()), std::system_error);
}