//
// Created by Deakin Simpson on 10/12/2026.
//

#include "FileDescriptorTest.hpp"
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

TEST(error_response, valid_error)
{
    const http_server::http::HttpError error {
        http_server::http::StatusCode::Ok,
        "details"
    };

    const auto response { http_server::error_response(error) };

    EXPECT_EQ(response.status_line.status_code,
        http_server::http::StatusCode::Ok);
    std::cerr << "version: " << response.status_line.version << std::endl;
    EXPECT_EQ(response.status_line.version, "HTTP/1.1");
    EXPECT_EQ(response.status_line.reason_phrase, "details");
}

namespace fs = std::filesystem;

TEST(read_file_bytes, reads_exact_contents)
{
    const fs::path path = fs::temp_directory_path() / "read_file_bytes_test.bin";
    const std::vector<std::byte> expected {
        std::byte{0x00}, std::byte{0x41}, std::byte{0xFF}, std::byte{0x0D}, std::byte{0x0A}
    };
    {
        std::ofstream out { path, std::ios::binary };
        out.write(reinterpret_cast<const char*>(expected.data()), expected.size());
    }

    const auto result = http_server::read_file_bytes(path);
    fs::remove(path);

    ASSERT_TRUE(result.has_value());
    EXPECT_EQ(*result, expected);
}

TEST(read_file_bytes, empty_file_gives_empty_vector)
{
    const fs::path path = fs::temp_directory_path() / "read_file_bytes_empty.bin";
    { std::ofstream out { path }; }

    const auto result = http_server::read_file_bytes(path);
    fs::remove(path);

    ASSERT_TRUE(result.has_value());
    EXPECT_TRUE(result->empty());
}

TEST(read_file_bytes, missing_file_returns_error)
{
    const auto result = http_server::read_file_bytes("/this/file/does/not/exist");

    ASSERT_FALSE(result.has_value());
    EXPECT_EQ(result.error(), FileDescriptorError::ReadError);
}

TEST(serialize, status_only)
{
    using http_server::http::Response;
    Response response {
        {"HTTP/1.1", http_server::http::StatusCode::Ok, "OK"},
        {},
        {}
    };

    const auto result { http_server::serialize(response) };
    EXPECT_EQ(result, "HTTP/1.1 200 OK\r\n"
                      "Content-Length: 0\r\n"
                      "Connection: close\r\n"
                      "\r\n");
}

std::vector<std::byte> to_bytes(std::string_view s)
{
    std::vector<std::byte> bytes(s.size());
    std::memcpy(bytes.data(), s.data(), s.size());
    return bytes;
}

TEST(serialize, headers_and_body)
{
    using http_server::http::Response;
    Response response {
        {"HTTP/1.1", http_server::http::StatusCode::Ok, "OK"},
        {},
        {to_bytes("hello world!")}
    };

    const auto result { http_server::serialize(response) };
    EXPECT_EQ(result, "HTTP/1.1 200 OK\r\n"
                      "Content-Length: 12\r\n"
                      "Connection: close\r\n"
                      "\r\n"
                      "hello world!");
}

TEST(build_get, valid_request)
{
    using http_server::http::Request;

    /* create temp file */
    const fs::path root { fs::temp_directory_path() / "build_get_root" };
    fs::create_directories(root);

    /* write to temp file */
    std::ofstream out { root / "test.txt", std::ios::binary };
    out << "hello world!";

    /* flush output so text does not sit in buffer */
    out.flush();

    /* build make ptr */
    auto ptr { std::make_unique<Request>(Request{
        {Method::GET, "test.txt", "HTTP/1.1"},
        {},
        {}
    })};

    /* build get result */
    const auto result { http_server::build_get(std::move(ptr), root) };

    /* remove temp file (cleanup) */
    fs::remove_all(root);

    ASSERT_TRUE(result.has_value());
    ASSERT_EQ(result->status_line.status_code, http_server::http::StatusCode::Ok);
    ASSERT_EQ(result->body, to_bytes("hello world!"));
}

TEST(build_get, missing_file)
{
    using http_server::http::Request;

    /* create temp file path */
    const fs::path root { fs::temp_directory_path() / "build_get_root" };
    fs::create_directories(root);

    /* build make ptr */
    auto ptr { std::make_unique<Request>(Request{
        {Method::GET, "test.txt", "HTTP/1.1"},
        {},
        {}
    })};

    /* build get result */
    const auto result { http_server::build_get(std::move(ptr), root) };

    /* remove temp directory (cleanup) */
    fs::remove_all(root);

    ASSERT_FALSE(result.has_value());
    ASSERT_EQ(result.error().status, http_server::http::StatusCode::Not_Found);
}

TEST(send_response, writes_serialized_response)
{
    using http_server::Connection;

    /* create a linked read and write fd, set connection to write fd */
    tests::FileDescriptorTest fd_test;

    /**
     * dup() creates a copy of the file descriptor
     */
    Connection connection { ::dup(fd_test.get_write_fd().file_descriptor_) };

    /* create a response */
    http_server::http::Response response {};
    response.status_line = { "HTTP/1.1", http_server::http::StatusCode::Ok, "OK" };
    response.body = to_bytes("hello");

    /* send response via connection */
    http_server::send_response(response, connection);

    /* create the expected received response serialized */
    const std::string expected { http_server::serialize(response) };

    /* create received string and set fully to null char */
    std::string received(expected.size(), '\0');

    /* read from read_fd into received */
    const auto n { ::read(fd_test.get_read_fd().file_descriptor_,
        received.data(), received.size()) };

    ASSERT_EQ(n, static_cast<ssize_t>(expected.size()));
    EXPECT_EQ(received, expected);
}

TEST(get_request, parse_request_line_and_headers)
{
    /* create linked fds */
    tests::FileDescriptorTest fds;

    /* link connection to the read end of the fds */
    http_server::Connection connection {
        ::dup(fds.get_read_fd().file_descriptor_)
    };

    fds.send("GET /index.html HTTP/1.1\r\nHost: localhost\r\n\r\n");
    fds.close_write_fd();

    const auto result { http_server::get_request(connection) };

    ASSERT_TRUE(result.has_value());
    ASSERT_EQ(result.value()->request_line.target, "/index.html");
    ASSERT_EQ(result.value()->request_line.version, "HTTP/1.1");
    ASSERT_EQ(result.value()->request_line.method, Method::GET);
}