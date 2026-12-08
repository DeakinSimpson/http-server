//
// Created by Deakin Simpson on 5/12/2026.
//

#include "gtest/gtest.h"
#include "BufferUtils.hpp"
#include "FileDescriptorTest.hpp"

namespace tests
{
    TEST(trim_crlf, trim_with_r_n)
    {
        std::string input { "test\r\n" };

        const auto result { trim_crlf(input.data(), input.size()) };

        EXPECT_EQ(result, input.size() - 2);
    }

    TEST(trim_crlf, trim_with_r)
    {
        std::string input { "test\r" };

        const auto result { trim_crlf(input.data(), input.size()) };

        EXPECT_EQ(result, input.size() - 1);
    }

    TEST(trim_crlf, trim_with_n)
    {
        std::string input { "test\n" };

        const auto result { trim_crlf(input.data(), input.size()) };

        EXPECT_EQ(result, input.size() - 1);
    }

    TEST(trim_crlf, trim_with_no_rn)
    {
        std::string input { "test" };

        const auto result { trim_crlf(input.data(), input.size()) };

        EXPECT_EQ(result, input.size());
    }

    TEST(read, read_valid_fd)
    {
        FileDescriptorTest fd_test {};
        const std::string msg { "hello world" };

        fd_test.send(msg);
        fd_test.close_write_fd();

        char out[16] {};
        const auto num_bytes {
            read(fd_test.get_read_fd(), fd_test.get_buffer(), out, 16)
        };

        /* check the buffer is what is expected */
        ASSERT_TRUE(num_bytes.has_value()); /* check std::expected */
        EXPECT_EQ(std::string_view(out, *num_bytes), msg);
    }

    TEST(read, read_closed_fd)
    {
        FileDescriptorTest fd_test {};
        const std::string msg { "hello world" };

        fd_test.close_write_fd();

        char out[16] {};
        const auto n { read(fd_test.get_read_fd(), fd_test.get_buffer(), out, 16) };

        ASSERT_FALSE(n.has_value());
        EXPECT_EQ(n.error(), FileDescriptorError::Closed);
    }

    TEST(readline, read_line_with_n)
    {
        FileDescriptorTest fd_test {};
        const std::string msg { "hello\nworld" };

        fd_test.send(msg);
        fd_test.close_write_fd();

        char out[16] {};
        const auto n { readline(fd_test.get_read_fd(), fd_test.get_buffer(), out) };

        ASSERT_TRUE(n.has_value());
        EXPECT_EQ(std::string_view(out, *n), "hello\n");
    }

    TEST(write, valid_write)
    {
        FileDescriptorTest fd_test {};
        char msg[] { ("hello world") };

        const auto result { write(fd_test.get_write_fd(), msg, sizeof(msg)) };
        fd_test.close_write_fd();

        char out[16];
        const auto n { readline(fd_test.get_read_fd(), fd_test.get_buffer(), out) };


        ASSERT_TRUE(result.has_value());
        ASSERT_EQ(result, sizeof(msg));
        ASSERT_EQ(std::string_view(out, *n), std::string_view(msg, sizeof(msg)));
    }

    TEST(write, write_to_closed_fd)
    {
        FileDescriptorTest fd_test {};
        char msg[] { "hello world" };

        fd_test.close_write_fd();
        const auto result { write(fd_test.get_write_fd(), msg, sizeof(msg)) };

        ASSERT_TRUE(!result.has_value());
        ASSERT_EQ(result.error(), FileDescriptorError::WriteError);
    }
}