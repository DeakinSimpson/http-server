//
// Created by Deakin Simpson on 8/12/2026.
//

#include <netdb.h>

#include "SocketUtils.hpp"
#include "gtest/gtest.h"

TEST(getaddrinfo_safe, valid_address)
{
    addrinfo hints {};
    hints.ai_family     = AF_INET;
    hints.ai_socktype   = SOCK_STREAM;
    hints.ai_flags      = AI_NUMERICHOST | AI_NUMERICSERV;

    addrinfo* result { nullptr };
    EXPECT_NO_THROW(
        http_server::getaddrinfo_safe("127.0.0.1", "8080", &hints, &result)
    );

    ASSERT_NE(result, nullptr);
    EXPECT_EQ(result->ai_family, AF_INET);

    ::freeaddrinfo(result);
}

TEST(getaddrinfo_safe, invalid_address)
{
    addrinfo hints {};
    hints.ai_family     = AF_INET;
    hints.ai_socktype   = SOCK_STREAM;
    hints.ai_flags      = AI_NUMERICHOST | AI_NUMERICSERV;

    addrinfo* result { nullptr };
    EXPECT_THROW(
        http_server::getaddrinfo_safe("not-an-ip", "8080", &hints, &result),
        std::runtime_error
    );
}

TEST(getaddrinfo_safe, failure_print_reason)
{
    addrinfo hints {};
    hints.ai_family     = AF_INET;
    hints.ai_socktype   = SOCK_STREAM;
    hints.ai_flags      = AI_NUMERICHOST | AI_NUMERICSERV;

    addrinfo* result { nullptr };

    testing::internal::CaptureStderr();
    EXPECT_THROW(
        http_server::getaddrinfo_safe("not-an-ip", "8080", &hints, &result),
        std::runtime_error
    );

    const std::string error { testing::internal::GetCapturedStderr() };
    EXPECT_NE(error.find("getaddrinfo failed: "), std::string::npos);
}

TEST(print_addrinfo, print_with_correct_format)
{
    addrinfo hints {};
    hints.ai_family     = AF_INET;
    hints.ai_socktype   = SOCK_STREAM;
    hints.ai_flags      = AI_NUMERICHOST | AI_NUMERICSERV;

    addrinfo* result { nullptr };
    EXPECT_NO_THROW(
        http_server::getaddrinfo_safe("127.0.0.1", "8080", &hints, &result)
    );

    testing::internal::CaptureStdout();
    http_server::print_addrinfo(result);
    const std::string output { testing::internal::GetCapturedStdout() };

    EXPECT_NE(output.find("listening on [127.0.0.1]:8080(family: IPv4)"),
        std::string::npos);

    ::freeaddrinfo(result);
}

TEST(open_listen_fd, non_numeric_port)
{
    EXPECT_THROW(http_server::open_listen_fd("not-a-port"), std::runtime_error);
}