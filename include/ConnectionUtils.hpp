//
// Created by Deakin Simpson on 29/11/2026.
//

#pragma once
#include <expected>
#include <optional>

#include "ErrorHandle.hpp"
#include "HTTP.hpp"

namespace http_server
{
    /**
     * this function reads buffer, then splits the string_view into sub
     * string_view's that are deliminated by delimiter and returns them as a
     * vector.
     *
     * @param buffer the buffer the elements will be read from
     * @param delimiter what char will be used to split the elements
     * @param bytes number of bytes until end of line
     * @param no_white_space how many word from 0 index that CANNOT have white spaces
     * @return a vector of elements retrieved from the line
     */
    static std::vector<std::string_view> get_buffer_elements(
        std::string_view buffer, const std::size_t bytes)
    {
        std::size_t i { 0 };
        std::vector<std::string_view> result;

        while (i < bytes)
        {
            /* skip the leading white spaces */
            while (i < bytes && std::isspace(buffer[i]))
            {
                ++i;
            }

            /* cache start of the string_view */
            const auto start { i };

            /* get the index up until whitespace */
            while (i < bytes && !std::isspace(buffer[i]))
            {
                ++i;
            }

            /* this removes blank being pushed at end */
            if (start < i)
            {
                result.push_back(buffer.substr(start, i - start));
            }
        }

        return result;
    }

    /**
     * Converts a string_view of the Method, from the buffer, and converts it
     * to the corresponding enum.
     *
     * @param method_sv string_view of the input method
     * @return http::Method associated with method_sv
     */
    static constexpr std::expected<http::Method, HttpError> parse_method(
        const std::string_view method_sv)
    {
        if (method_sv == "GET")     return http::Method::GET;
        if (method_sv == "HEAD")    return http::Method::HEAD;
        if (method_sv == "POST")    return http::Method::POST;
        if (method_sv == "PUT")     return http::Method::PUT;
        if (method_sv == "DELETE")  return http::Method::DELETE;
        if (method_sv == "CONNECT") return http::Method::CONNECT;
        if (method_sv == "OPTIONS") return http::Method::OPTIONS;
        if (method_sv == "TRACE")   return http::Method::TRACE;

        return http_error(http::StatusCode::Bad_Request, "malformed headers");
    }
}
