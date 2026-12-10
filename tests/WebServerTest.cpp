//
// Created by Deakin Simpson on 9/12/2026.
//

#include "Request.hpp"
#include "WebServer.hpp"
#include "WebServerUtils.hpp"
#include "gtest/gtest.h"

using http_server::http::Request;
using http_server::http::RequestLine;
using http_server::http::Method;

TEST(process_request, valid_request)
{
    using http_server::http::Request;
    auto ptr {
        std::make_unique<Request>(Request{
            RequestLine{
                Method::GET,
                "/",
                "HTTP/1.1"
            },
            {},
            {}
        })
    };

    std::filesystem::path test_root { "./" };
    http_server::Connection connection {};

    testing::internal::CaptureStderr();
    http_server::process_request(std::move(ptr), [](const http_server::http::Response&,
        http_server::Connection&){
        std::cerr << "lambda cerr" << std::endl;
    }, test_root, connection);

    const auto capture { testing::internal::GetCapturedStderr() };

    EXPECT_NE(capture.find("lambda cerr"), std::string::npos);
}