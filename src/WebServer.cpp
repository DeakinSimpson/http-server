//
// Created by Deakin Simpson on 20/11/2026.
//

#include "../include/WebServer.hpp"

#include "HTTP.hpp"
#include <format>
#include <fstream>
#include <sstream>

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
                auto request { connection_.get_request() };

                if (request.has_value())
                {
                    process_request(std::move(request.value()));
                }
                else if (const auto* http = std::get_if<HttpError>(&request.error()))
                {
                    send(error_response(*http));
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
     */
    void WebServer::process_request(std::unique_ptr<http::Message> request)
    {
        /* get the method and build response based on method */
        const http::Method method {
            std::get<http::RequestLine>(request->start_line).method
        };

        /* get the response */
        std::expected<http::Message, HttpError> response;
        switch (method)
        {
        case http::Method::GET:
            response = build_get(std::move(request), root_);
            break;
        default:
            response = http_error(
                http::StatusCode::Not_Implemented, "method not supported");
        }

        send(response ? *response : error_response(response.error()));
    }

    /**
     * gets the message and serializes it to a std::string
     *
     * @param message the message to be sent to the client
     */
    void WebServer::send(const http::Message& message)
    {
        auto bytes { serialize(message) };
        connection_.write(bytes.data(), bytes.size());
    }
}
