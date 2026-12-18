//
// Created by Deakin Simpson on 28/11/2026.
//

#pragma once
#include <filesystem>
#include <fstream>
#include <functional>


#include "BufferUtils.hpp"
#include "Connection.hpp"
#include "Request.hpp"

namespace http_server
{
    http::Response error_response(const http::HttpError& error);

    std::filesystem::path build_relative_path(std::filesystem::path root,
        std::filesystem::path relative_path);

    std::expected<std::vector<std::byte>, FileDescriptorError>
    read_file_bytes(std::filesystem::path file_path);

    /**
     * Takes int message and returns the serialized string
     *
     * @param message the message to be converted to a string
     * @return the string version of the message
     */
    std::string serialize(const http::Response& message);

    std::expected<http::Response, http::HttpError> build_get(
    std::unique_ptr<http::Request> request, const std::filesystem::path& root);

    std::expected<std::unique_ptr<http::Request>, RequestError>
    get_request(Connection& connection);

    /**
     * gets the message and serializes it to a std::string
     *
     * @param message the message to be sent to the client
     * @param connection the connection to write to
     */
    void send_response(const http::Response& message,
        Connection& connection);

    /**
     * this function will take in a request then create a response or drop it
     * based on its contents.
     *
     * @param request the request to be processed
     * @param request_command
     */
    void process_request(std::unique_ptr<http::Request> request,
        const std::function<
            void(const http::Response&, Connection&)
        >& request_command, std::filesystem::path& root,
        Connection& connection);
}
