//
// Created by Deakin Simpson on 9/12/2026.
//

#include "Request.hpp"
#include "gtest/gtest.h"

using http_server::http::Request;
using http_server::http::RequestLine;
using http_server::http::Method;

TEST(process_request, valid_request)
{
    using http_server::http::Request;
    const auto ptr {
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

    
}