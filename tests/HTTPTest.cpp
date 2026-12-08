//
// Created by Deakin Simpson on 2/12/2026.
//

#include "HTTP.hpp"
#include "gtest/gtest.h"

namespace tests
{
    TEST(parse_method, parses_all_known_methods)
    {
        struct TestCase
        {
            std::string_view input;
            http_server::http::Method expected;
        };

        constexpr TestCase test_cases[]
        {
            {"GET",     http_server::http::Method::GET      },
            {"HEAD",    http_server::http::Method::HEAD     },
            {"POST",    http_server::http::Method::POST     },
            {"PUT",     http_server::http::Method::PUT      },
            {"DELETE",  http_server::http::Method::DELETE   },
            {"CONNECT", http_server::http::Method::CONNECT  },
            {"OPTIONS", http_server::http::Method::OPTIONS  },
            {"TRACE",   http_server::http::Method::TRACE    }
        };

        for (const auto& [input, expected] : test_cases)
        {
            EXPECT_EQ(http_server::http::parse_method(input), expected)
                << "input: " << input;
        }
    }

    TEST(parse_method, unexpected_form_malformed_method)
    {
        constexpr std::string_view test_cases[]
        {
            " GET",
            "GETX",
            "",
            "BAD",
            " ",
            "get",
        };

        for (const auto& test_case : test_cases)
        {
            const auto result {
                http_server::http::parse_method(test_case).error()
            };

            EXPECT_EQ(result.status,
                http_server::http::StatusCode::Bad_Request);
            EXPECT_EQ(result.detail, "malformed header");
        }
    }

    TEST(get_buffer_elements, returns_valid_results)
    {
        struct Test
        {
            std::string_view buffer;
            std::size_t buffer_size;
        };
        struct TestCase
        {
            Test input;
            std::vector<std::string_view> expected;
        };

        const TestCase test_cases[]
        {
            {{"GET / HTTP/1.1", 14}, {"GET", "/", "HTTP/1.1"}},
            {{"     GET      /     HTTP/1.1   ", 42}, {"GET", "/", "HTTP/1.1"}},
            {{"", 0}, {}},
            {{" ", 1}, {}}
        };

        for (const auto& [input, expected] : test_cases)
        {
            EXPECT_EQ(
                http_server::get_buffer_elements(input.buffer, input.buffer_size),
                expected);
        }
    }

    TEST(http_error, status_and_detail)
    {
        const auto result { http_server::http::http_error(
            http_server::http::StatusCode::Bad_Request, "bad request") };

        EXPECT_EQ(result.error().status,
            http_server::http::StatusCode::Bad_Request);
        EXPECT_EQ(result.error().detail, "bad request");
    }

    TEST(http_error, status_no_detail)
    {
        const auto result { http_server::http::http_error(
            http_server::http::StatusCode::Bad_Request) };

        EXPECT_EQ(result.error().detail.size(), 0);
    }

    TEST(parse_request_line, valid_request_line)
    {
        using http_server::http::parse_request_line;

        std::string request_line { "GET / HTTP/1.1" };
        const auto result { parse_request_line(request_line) };

        EXPECT_TRUE(result.has_value());
        EXPECT_EQ(result->method, http_server::http::Method::GET);
        EXPECT_EQ(result->target, "/");
        EXPECT_EQ(result->version, "HTTP/1.1");
    }

    TEST(parse_request_line, invalid_method)
    {
        using http_server::http::parse_request_line;

        std::string request_line { "NULL / HTTP/1.1" };
        const auto result { parse_request_line(request_line) };

        EXPECT_FALSE(result.has_value());
        EXPECT_EQ(result.error().status,
            http_server::http::StatusCode::Bad_Request);
    }

    TEST(parse_field_line, valid_field_line)
    {
        using http_server::http::parse_field_line;

        constexpr std::string field_line { "key:value" };
        const auto result { parse_field_line(field_line) };

        EXPECT_TRUE(result.has_value());
        EXPECT_EQ(result->first, "key");
        EXPECT_EQ(result->second, "value");
    }

    TEST(parse_field_line, leading_white_space)
    {
        using http_server::http::parse_field_line;

        constexpr std::string field_line { " key: value" };
        const auto result { parse_field_line(field_line) };

        EXPECT_FALSE(result.has_value());
        EXPECT_EQ(result.error().status,
            http_server::http::StatusCode::Bad_Request);
    }

    TEST(parse_field_line, trailing_white_space)
    {
        using http_server::http::parse_field_line;

        constexpr std::string field_line { "key:value       " };
        const auto result { parse_field_line(field_line) };

        EXPECT_TRUE(result.has_value());
        EXPECT_EQ(result->first, "key");
        EXPECT_EQ(result->second, "value");
    }

    TEST(parse_field_line, multiple_colons)
    {
        using http_server::http::parse_field_line;

        const std::string field_line { "key: value: second value" };
        const auto result { parse_field_line(field_line) };

        EXPECT_TRUE(result.has_value());
        EXPECT_EQ(result->first, "key");
        EXPECT_EQ(result->second, "value: second value");
    }
}
