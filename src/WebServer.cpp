//
// Created by Deakin Simpson on 20/11/2026.
//

#include "../include/WebServer.hpp"

#include "HTTP.hpp"
#include <fstream>
#include <sstream>
#include <expected>
#include <variant>
#include "Connection.hpp"
#include "WebServerUtils.hpp"

namespace http_server
{
    /**
     * starts the web servers loop
     */
    void WebServer::start()
    {
        std::cout << "web server starting..." << std::endl;
        while (true)
        {
            try
            {
                connection_.accept(socket_);
            }
            catch (const std::exception& e)
            {
                std::cerr << "accept error: " << e.what() << '\n';
                continue;
            }

            try
            {
                connection_.print_client_socket();
                auto request { get_request(connection_) };

                if (request.has_value())
                {
                    process_request(std::move(request.value()), send_response);
                }
                else if (const auto* http = std::get_if<http::HttpError>(
                    &request.error()))
                {
                    send_response(error_response(*http), connection_);
                }
                else
                {
                    std::cout << "client disconnected\n";
                }

            }
            catch (const std::exception& e)
            {
                std::cerr << "request error: " << e.what() << '\n';
            }

            try
            {
                connection_.close();
            }
            catch (const std::exception& e)
            {
                std::cerr << "close error: " << e.what() << '\n';
            }
        }
    }

    /**
     * this function will take in a request then create a response or drop it
     * based on its contents.
     *
     * @param request the request to be processed
     * @param request_command
     */
    void WebServer::process_request(std::unique_ptr<http::Request> request,
        const std::function<
            void(const http::Response&, Connection&)
        >& request_command)
    {
        /* get the response */
        std::expected<http::Response, http::HttpError> response;
        switch (request->request_line.method)
        {
        case http::Method::GET:
            response = build_get(std::move(request), root_);
            break;
        default:
            response = http_error(
                http::StatusCode::Not_Implemented, "method not supported");
        }

        request_command(response ? *response : error_response(response.error()),
            connection_);
    }
}
