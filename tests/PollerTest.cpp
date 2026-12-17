//
// Created by Deakin Simpson on 17/12/2026.
//

#include "FileDescriptorTest.hpp"
#include "Poller.hpp"
#include "gtest/gtest.h"

TEST(insert, add_valid_fd_succeeds)
{
    tests::FileDescriptorTest fds {};
    http_server::Poller poller {};

    EXPECT_TRUE(poller.insert(fds.get_read_fd().file_descriptor_));
}

TEST(insert, add_invalid_fd_fails)
{
    tests::FileDescriptorTest fds {};
    http_server::Poller poller {};

    fds.close_write_fd();
    EXPECT_FALSE(poller.insert(fds.get_write_fd().file_descriptor_));
}

TEST(insert, add_same_fd_fails)
{
    tests::FileDescriptorTest fds {};
    http_server::Poller poller {};

    EXPECT_TRUE(poller.insert(fds.get_read_fd().file_descriptor_));
    EXPECT_FALSE(poller.insert(fds.get_read_fd().file_descriptor_));
}

TEST(remove, remove_valid_connection)
{
    tests::FileDescriptorTest fds {};
    http_server::Poller poller {};

    ASSERT_TRUE(poller.insert(fds.get_read_fd().file_descriptor_));

    EXPECT_TRUE(poller.remove(fds.get_read_fd().file_descriptor_));
}

TEST(remove, remove_invalid_connection_fails)
{
    tests::FileDescriptorTest fds {};
    http_server::Poller poller {};

    EXPECT_FALSE(poller.remove(-1));
}