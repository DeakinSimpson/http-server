//
// Created by Deakin Simpson on 20/11/2026.
//

#include "../include/WebServer.hpp"

#include "HTTP.hpp"
#include <fstream>
#include <expected>
#include <variant>
#include "Connection.hpp"
#include "WebServerUtils.hpp"
#include "ConnectionUtils.hpp"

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
                connection_ = Connection{accept_con(socket_)};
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
                    process_request(std::move(request.value()), send_response,
                        root_, connection_);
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
}
