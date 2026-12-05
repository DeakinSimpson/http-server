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
