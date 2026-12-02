//
// Created by Deakin Simpson on 21/11/2026.
//

#pragma once
#include <expected>
#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>
#include "ErrorHandle.hpp"

namespace http_server::http
{
    enum class Method /* request methods */
    {
        GET,
        HEAD,
        POST,
        PUT,
        DELETE,
        CONNECT,
        OPTIONS,
        TRACE,
    };

    /**
     * Not all of these (in fact very few) will be implemented,
     * however they are all here for fast, future implementation.
     */
    enum class StatusCode : std::uint16_t
    {
        Continue                = 100,
        Switching_Protocols     = 101,
        Ok                      = 200,
        Created                 = 201,
        Accepted                = 202,
        Non_Authoritative_Info  = 203,
        No_Content              = 204,
        Reset_Connection        = 205,
        Partial_Content         = 206,
        Multiple_Choices        = 300,
        Moved_Permanently       = 301,
        Found                   = 302,
        See_Other               = 303,
        Not_Modified            = 304,
        Use_Proxy               = 305,
        Unused_306              = 306,
        Temporary_Redirection   = 307,
        Permanent_Redirection   = 308,
        Bad_Request             = 400,
        Unauthorized            = 401,
        Payment_Required        = 402,
        Forbidden               = 403,
        Not_Found               = 404,
        Method_Not_Allowed      = 405,
        Not_Acceptable          = 406,
        Proxy_Auth_Required     = 407,
        Request_Timeout         = 408,
        Conflict                = 409,
        Gone                    = 410,
        Length_Required         = 411,
        Precondition_Failed     = 412,
        Content_Too_Large       = 413,
        URI_Too_Long            = 414,
        Unsupported_Media_Type  = 415,
        Range_Not_Satisfiable   = 416,
        Expectation_Failed      = 417,
        Unused_418              = 418,
        Misdirected_Request     = 421,
        Unprocessable_Content   = 422,
        Upgrade_Required        = 423,
        Internal_Server_Error   = 500,
        Not_Implemented         = 501,
        Bad_Gateway             = 502,
        Service_Unavailable     = 503,
        Gateway_Timeout         = 504,
        HTTP_Version_Not_Supp   = 505,
    };

    constexpr std::uint16_t code(const StatusCode status_code)
    {
        return static_cast<std::uint16_t>(status_code);
    }

    /**
     *
     *
     * @param status input status
     * @return reason phase assosiated with the status
     */
    constexpr std::string_view reason_phrase(const StatusCode status)
    {
        switch (status)
        {
            /* 1xx - Informational */
            case StatusCode::Continue:               return "Continue";
            case StatusCode::Switching_Protocols:    return "Switching Protocols";

            /* 2xx - Success */
            case StatusCode::Ok:                     return "OK";
            case StatusCode::Created:                return "Created";
            case StatusCode::Accepted:               return "Accepted";
            case StatusCode::Non_Authoritative_Info: return "Non-Authoritative Information";
            case StatusCode::No_Content:             return "No Content";
            case StatusCode::Reset_Connection:       return "Reset Content";
            case StatusCode::Partial_Content:        return "Partial Content";

            /* 3xx - Redirection */
            case StatusCode::Multiple_Choices:       return "Multiple Choices";
            case StatusCode::Moved_Permanently:      return "Moved Permanently";
            case StatusCode::Found:                  return "Found";
            case StatusCode::See_Other:              return "See Other";
            case StatusCode::Not_Modified:           return "Not Modified";
            case StatusCode::Use_Proxy:              return "Use Proxy";
            case StatusCode::Unused_306:             return "Unused";
            case StatusCode::Temporary_Redirection:  return "Temporary Redirect";
            case StatusCode::Permanent_Redirection:  return "Permanent Redirect";

            /* 4xx - Client Error */
            case StatusCode::Bad_Request:            return "Bad Request";
            case StatusCode::Unauthorized:           return "Unauthorized";
            case StatusCode::Payment_Required:       return "Payment Required";
            case StatusCode::Forbidden:              return "Forbidden";
            case StatusCode::Not_Found:              return "Not Found";
            case StatusCode::Method_Not_Allowed:     return "Method Not Allowed";
            case StatusCode::Not_Acceptable:         return "Not Acceptable";
            case StatusCode::Proxy_Auth_Required:    return "Proxy Authentication Required";
            case StatusCode::Request_Timeout:        return "Request Timeout";
            case StatusCode::Conflict:               return "Conflict";
            case StatusCode::Gone:                   return "Gone";
            case StatusCode::Length_Required:        return "Length Required";
            case StatusCode::Precondition_Failed:    return "Precondition Failed";
            case StatusCode::Content_Too_Large:      return "Content Too Large";
            case StatusCode::URI_Too_Long:           return "URI Too Long";
            case StatusCode::Unsupported_Media_Type: return "Unsupported Media Type";
            case StatusCode::Range_Not_Satisfiable:  return "Range Not Satisfiable";
            case StatusCode::Expectation_Failed:     return "Expectation Failed";
            case StatusCode::Unused_418:             return "Unused";
            case StatusCode::Misdirected_Request:    return "Misdirected Request";
            case StatusCode::Unprocessable_Content:  return "Unprocessable Content";
            case StatusCode::Upgrade_Required:       return "Upgrade Required";

            /* 5xx - Server Error */
            case StatusCode::Internal_Server_Error:  return "Internal Server Error";
            case StatusCode::Not_Implemented:        return "Not Implemented";
            case StatusCode::Bad_Gateway:            return "Bad Gateway";
            case StatusCode::Service_Unavailable:    return "Service Unavailable";
            case StatusCode::Gateway_Timeout:        return "Gateway Timeout";
            case StatusCode::HTTP_Version_Not_Supp:  return "HTTP Version Not Supported";
        }

        /* only reachable if someone casts an int that isn't in the enum */
        return "Unknown";
    }

    enum class ConnectionError
    {
        Closed,
        ReadError,
    };

    struct HttpError
    {
        StatusCode    status;
        std::string         detail;
    };

    inline std::unexpected<HttpError> http_error(StatusCode status,
        std::string detail = {})
    {
        return std::unexpected(HttpError{ status, std::move(detail) });
    }

    using RequestError = std::variant<ConnectionError, HttpError>;

    template <typename F, typename... Args>
    static auto system_error_handle(F&& func,
        const std::string& error_msg, Args&&... args)
    {
        /**
         * i was getting some really wiered errors, so i needed to use
         * std::invoke to call the function, none of the errors actually
         * caused runtime or compiletime errors but clang did not like it
         */
        const auto status {
            std::invoke(std::forward<F>(func),
            std::forward<Args>(args)...)
        };

        if (status == -1)
        {
            const int error_code { errno };
            std::cerr << error_msg << ": " << strerror(error_code) << '\n';

            throw std::system_error(
                error_code,
                std::generic_category(),
                error_msg
            );
        }

        return status;
    }

    struct RequestLine /* for client requests */
    {
            Method              method;     /* http request method */
            std::string         target;     /* path to URI */
            std::string         version;    /* clients http version */
    };

    struct StatusLine /* for server responses */
    {
        std::string     version;
        StatusCode      status_code;
        std::string     reason_phrase;
    };

    using Field = std::pair<std::string_view, std::string_view>;
    using FieldLines = std::vector<Field>;

    struct Request
    {
        RequestLine             request_line;
        FieldLines              field_lines;
        std::vector<std::byte>  body;
    };

    struct Response
    {
        StatusLine              status_line;
        FieldLines              field_lines;
        std::vector<std::byte>  body;
    };

    /**
     * this function reads buffer, then splits the string_view into sub
     * string_view's that are deliminated by delimiter and returns them as a
     * vector.
     *
     * @param buffer the buffer the elements will be read from
     * @param bytes number of bytes until end of line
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

    /**
     * Converts a string_view of the Method, from the buffer, and converts it
     * to the corresponding enum.
     *
     * @param method_sv string_view of the input method
     * @return http::Method associated with method_sv
     */
    static constexpr std::expected<Method, HttpError> parse_method(
        const std::string_view method_sv)
    {
        if (method_sv == "GET")     return Method::GET;
        if (method_sv == "HEAD")    return Method::HEAD;
        if (method_sv == "POST")    return Method::POST;
        if (method_sv == "PUT")     return Method::PUT;
        if (method_sv == "DELETE")  return Method::DELETE;
        if (method_sv == "CONNECT") return Method::CONNECT;
        if (method_sv == "OPTIONS") return Method::OPTIONS;
        if (method_sv == "TRACE")   return Method::TRACE;

        return http_error(http::StatusCode::Bad_Request, "malformed header");
    }

    static std::expected<RequestLine, HttpError> parse_request_line(
        const std::string_view line)
    {
        const auto elements { get_buffer_elements(line, line.size()) };

        /* if request line has more then 3 elements, drop */
        if (elements.size() != 3)
        {
            return http_error(http::StatusCode::Bad_Request, "malformed headers");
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

    static std::expected<Field, HttpError> parse_field_line(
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

        return std::make_pair(field_name, value);
    }
}
