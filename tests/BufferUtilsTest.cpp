//
// Created by Deakin Simpson on 5/12/2026.
//

#include "gtest/gtest.h"
#include "BufferUtils.hpp"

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
    int file_descriptors[2];
    ASSERT_EQ(pipe(file_descriptors), 0);
    FileDescriptor read_fd { file_descriptors[0] };

    /* write to fd[1] (write fd) */
    ::write(file_descriptors[1], "hello world", 11);
    ::close(file_descriptors[1]);

    /* read from read_fd to out */
    Buffer buffer {};
    char out[16] {};
    const auto num_bytes { read(read_fd, buffer, out, 16) };

    /* check the buffer is what is expected */
    ASSERT_TRUE(num_bytes.has_value()); /* check std::expected */
    EXPECT_EQ(std::string_view(out, *num_bytes), "hello world");
}

TEST(read, read_closed_fd)
{
    int file_descriptors[2];
    ASSERT_EQ(pipe(file_descriptors), 0);
    FileDescriptor read_fd { file_descriptors[0] };

    /* close write fd immediatly */
    ::close(file_descriptors[1]);

    Buffer buffer {};
    char out[16] {};
    const auto n { read(read_fd, buffer, out, 16) };

    ASSERT_FALSE(n.has_value());
    EXPECT_EQ(n.error(), FileDescriptorError::Closed);
}
