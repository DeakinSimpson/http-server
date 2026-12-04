//
// Created by Deakin Simpson on 4/12/2026.
//

#pragma once
#include <cstddef>

/**
 * this function trims the \r\n (crlf) from the end of the bugger
 *
 * @param buffer the buffer that will be trimmed
 * @param length the length of the bytes in the buffer
 * @return the new length of bytes in the buffer
 */
inline std::size_t trim_crlf(char* buffer, size_t length)
{
    /* remove /r/n from the end of the http line */
    while (length > 0 && (buffer[length - 1] == '\n'
        || buffer[length - 1] == '\r'))
    {
        buffer[--length] = '\0';
    }

    /* return the new length of the buffer */
    return length;
}