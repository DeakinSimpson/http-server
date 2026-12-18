//
// Created by Deakin Simpson on 18/12/2026.
//

#include "HTTP.hpp"

#include <cctype>
#include <string_view>
#include <vector>


namespace http_server
{
    std::vector<std::string_view> get_buffer_elements(
            std::string_view buffer, const std::size_t bytes)
    {
        std::size_t i { 0 };
        std::vector<std::string_view> result;

        while (i < bytes)
        {
            /* skip the leading white spaces */
            while (i < bytes && std::isspace(buffer[i]))
                ++i;

            /* cache start of the string_view */
            const auto start { i };

            /* get the index up until whitespace */
            while (i < bytes && !std::isspace(buffer[i]))
                ++i;

            /* this removes blank being pushed at end */
            if (start < i)
            {
                const auto string { buffer.substr(start, i - start) };
                if (!string.empty()) { result.push_back(std::move(string)); }
            }
        }

        return result;
    }

    namespace http
    {
        std::expected<RequestLine, HttpError> parse_request_line(
            const std::string_view line)
        {
            const auto elements { get_buffer_elements(line, line.size()) };

            /* if request line has more then 3 elements, drop */
            if (elements.size() != 3)
            {
                return http_error(StatusCode::Bad_Request, "malformed headers");
            }

            /* get the method from the first element */
            const auto method { parse_method(elements[0]) };

            /* was the method given a valid method? */
            if (!method.has_value())
            {
                return std::unexpected(method.error());
            }

            /* return the http::RequestLine */
            return http::RequestLine {
                method.value(),
                std::string(elements[1]),
                std::string(elements[2])
            };
        }

        std::expected<Field, HttpError> parse_field_line(
            const std::string_view line)
        {
            const auto colon { line.find(':') };

            /* if unable to find colon, or no field-name */
            if (colon == std::string_view::npos || colon == 0)
            {
                return http_error(StatusCode::Bad_Request, "malformed header");
            }

            /* get the field-name (everything before colon) */
            std::string_view field_name { line.substr(0, colon) };

            /* if field_name contains whitespaces, error */
            if (field_name.find_first_of(" \t") != std::string_view::npos)
            {
                return http_error(StatusCode::Bad_Request, "malformed header");
            }

            /* get value after the name */
            std::string_view value { line.substr(colon + 1) };

            /* find first character that is not whitespace */
            const auto first { value.find_first_not_of(" \t") };

            /* find the last character that is not a whitespace */
            const auto last  { value.find_last_not_of(" \t") };

            /* if the first value is end of string, return empty */
            value = (first == std::string_view::npos) ? std::string_view{}
            : value.substr(first, last - first + 1);

            return std::make_pair(std::string(field_name), std::string(value));
        }
    }
}
