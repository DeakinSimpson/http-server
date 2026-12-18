//
// Created by Deakin Simpson on 21/11/2026.
//

#pragma once
#include <expected>
#include <iostream>
#include <string>
#include <vector>

namespace http_server
{
    /**
     * this function reads buffer, then splits the string_view into sub
     * string_view's that are deliminated by delimiter and returns them as a
     * vector.
     *
     * @param buffer the buffer the elements will be read from
     * @param bytes number of bytes until end of line
     * @return a vector of elements retrieved from the line
     */
    inline std::vector<std::string_view> get_buffer_elements(
        std::string_view buffer, const std::size_t bytes);

namespace http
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
    constexpr std::string_view reason_phrase(const StatusCode status);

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

    using Field = std::pair<std::string, std::string>;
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
     * Converts a string_view of the Method, from the buffer, and converts it
     * to the corresponding enum.
     *
     * @param method_sv string_view of the input method
     * @return http::Method associated with method_sv
     */
    constexpr std::expected<Method, HttpError> parse_method(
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

    inline std::expected<RequestLine, HttpError> parse_request_line(
        std::string_view line);

    inline std::expected<Field, HttpError> parse_field_line(
        std::string_view line);
}
}
