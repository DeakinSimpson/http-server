//
// Created by Deakin Simpson on 18/12/2026.
//

#include "BufferUtils.hpp"

#include <cerrno>
#include <iostream>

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