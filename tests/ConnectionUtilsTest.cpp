//
// Created by Deakin Simpson on 1/12/2026.
//

#include <gtest/gtest.h>

#include "ConnectionUtils.hpp"
#include "HTTP.hpp"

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
            EXPECT_EQ(http_server::parse_method(input), expected) << "input: "
                << input;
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
            const auto result { http_server::parse_method(test_case).error() };

            EXPECT_EQ(result.status, http_server::http::StatusCode::Bad_Request);
            EXPECT_EQ(result.detail, "malformed header");
        }
    }
} // tests