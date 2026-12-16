//
// Created by Deakin Simpson on 4/12/2026.
//

#pragma once
#include <cstddef>
#include <expected>
#include <cstring>

#include "FileDescriptor.hpp"
#include "FileDescriptorError.hpp"
#include "Buffer.hpp"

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

/**
 * reads n bytes from data.file_descriptor to user_buffer
 *
 * @param output_buffer the buffer that will be written to from the fd
 * @param n the number of bytes that will be read from the fd buffer
 * @return the number of bytes read (-1 if read error)
 */
inline std::expected<std::size_t, FileDescriptorError>
read(FileDescriptor& fd, Buffer& buffer, char* output_buffer, const size_t n)
{
    while (buffer.unread_bytes_count_ <= 0) /* fill the buffer */
    {
        buffer.unread_bytes_count_ = ::read(fd.file_descriptor_,
            buffer.bytes_.data(), buffer.bytes_.size());

        if (buffer.unread_bytes_count_ < 0)
        {
            const int error_code { errno };
            if (error_code != EINTR)
            {
                std::cerr << "buffer read error: " << strerror(error_code)
                    << std::endl;

                return std::unexpected(FileDescriptorError::InterSysCall);
            }
        }
        else if (buffer.unread_bytes_count_ == 0) /* EOF */
        {
            return std::unexpected(FileDescriptorError::Closed);
        }
        else
        {
            buffer.next_byte_ = buffer.bytes_.data();
        }
    }

    /* copy data from data buffer to buffer */
    int bytes_read = std::min(static_cast<int>(n), buffer.unread_bytes_count_);
    std::memcpy(output_buffer, buffer.next_byte_, bytes_read);

    /* set next byte to end of buffer and decrement the unread bytes */
    buffer.next_byte_ += bytes_read;
    buffer.unread_bytes_count_ -= bytes_read;

    /* return the number of bytes read */
    return bytes_read;
}

/**
 * this function will read 1 byte at a time via io_read until it reads \n
 * this is when it will stop reading and return the number of bytes that
 * were read.
 *
 * @param user_buffer where the buffer will be written
 * @param max_length the max length the line can be
 * @return the number of bytes in the line
 */
inline std::expected<std::size_t, FileDescriptorError>
readline(FileDescriptor& fd, Buffer& buffer, char* user_buffer, size_t max_length = MAX_LINE)
{

    size_t                                          i;
    std::expected<std::size_t, FileDescriptorError> read_count;
    char                                            c;

    /* read 1 byte at a time until max_length bytes read, EOF or \n */
    for (i = 1; i < max_length; ++i)
    {
        if ((read_count = read(fd, buffer, &c, 1)) == 1)
        {
            *user_buffer++ = c;

            if (c == '\n')
            {
                ++i;
                break;
            }
        }
        else if (read_count.error() == FileDescriptorError::Closed)
        {
            if (i == 1)
            {
                return std::unexpected(FileDescriptorError::Closed); /* EOF no data read */
            }
            break; /* EOF > 0 bytes read */
        }
        else
        {
            return std::unexpected(read_count.error());
        }
    }

    *user_buffer = 0;
    return i - 1;
}

/**
 *
 * @param fd the fd where the bytes will be writen too
 * @param input_buffer the bytes that will be written to fd
 * @param input_buffer_num_bytes the number of bytes being written
 * @return the number of bytes written (negative if error)
 */
inline std::expected<std::size_t, FileDescriptorError> write(
    FileDescriptor& fd, char* input_buffer, std::size_t input_buffer_num_bytes)
{
    std::size_t remaining_bytes { input_buffer_num_bytes };
    ssize_t bytes_written {};
    char* buffer_ptr { input_buffer };

    /* write until no remaining bytes */
    while (remaining_bytes > 0)
    {
        if ((bytes_written =
            ::write(fd.file_descriptor_, buffer_ptr, remaining_bytes)) <= 0)
        { /* an error occured while writing */

            /* if sig interrupt, rewrite */
            if (errno == EINTR)
            {
                return std::unexpected(FileDescriptorError::InterSysCall);
            }

            /* otherwise fail */
            return std::unexpected(FileDescriptorError::WriteError);
        }

        /* decrement bytes */
        remaining_bytes -= bytes_written;
        buffer_ptr += bytes_written;
    }

    /* return bytes written */
    return input_buffer_num_bytes;
}