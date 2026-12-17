//
// Created by Deakin Simpson on 17/12/2026.
//

#include "FileDescriptorTest.hpp"
#include "Poller.hpp"
#include "gtest/gtest.h"

TEST(Poller, add_valid_fd_succeeds)
{
    tests::FileDescriptorTest fds {};
    http_server::Poller poller {};

    EXPECT_NO_THROW(poller.add(fds.get_read_fd().file_descriptor_));
}
