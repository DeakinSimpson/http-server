//
// Created by Deakin Simpson on 17/12/2026.
//

#include "FileDescriptorTest.hpp"
#include "Poller.hpp"
#include "gtest/gtest.h"

TEST(add, add_valid_fd_succeeds)
{
    tests::FileDescriptorTest fds {};
    http_server::Poller poller {};

    EXPECT_TRUE(poller.add(fds.get_read_fd().file_descriptor_));
}

TEST(add, add_invalid_fd_fails)
{
    tests::FileDescriptorTest fds {};
    http_server::Poller poller {};

    fds.close_write_fd();
    EXPECT_FALSE(poller.add(fds.get_write_fd().file_descriptor_));
}

TEST(add, add_same_fd_fails)
{
    tests::FileDescriptorTest fds {};
    http_server::Poller poller {};

    EXPECT_TRUE(poller.add(fds.get_read_fd().file_descriptor_));
    EXPECT_FALSE(poller.add(fds.get_read_fd().file_descriptor_));
}