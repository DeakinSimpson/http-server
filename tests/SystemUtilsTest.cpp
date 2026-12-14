//
// Created by Deakin Simpson on 9/12/2026.
//

#include "SystemUtils.hpp"
#include "gtest/gtest.h"

TEST(system_error_handle, returns_result_on_success)
{
    const auto result { system_error_handle(
        [](){ return 5; }, "lambda failed") };
    EXPECT_EQ(result, 5);
}

TEST(system_error_handle, forwards_arguements)
{
    const auto result { system_error_handle([](int a, int b)
    {
        return a + b;
    }, "lambda failed", 2, 3) };

    EXPECT_EQ(result, 5);
}

TEST(system_error_handle, throws_on_system_error)
{
    try
    {
        system_error_handle([](){
            errno = -1; return -1;
        }, "lamda failed");

        FAIL();
    } catch (const std::system_error& e)
    {
        EXPECT_EQ(e.code().value(), -1);
        EXPECT_NE(std::string(e.what()).find("lamda failed"), std::string::npos);
    }
}
