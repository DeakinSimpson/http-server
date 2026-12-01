//
// Created by Deakin Simpson on 21/11/2026.
//

#pragma once
#include <string>
#include <unordered_map>
#include <variant>
#include <vector>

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

    using FieldLines = std::vector<std::pair<std::string, std::string>>;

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
}
