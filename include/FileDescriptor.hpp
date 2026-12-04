//
// Created by Deakin Simpson on 2/12/2026.
//

#pragma once
#include <array>
#include <unistd.h>
#include <expected>
#include <cerrno>
#include <iostream>

/* default variables */
inline constexpr int BACKLOG_SIZE { 1024 };
inline constexpr int MAX_LINE { 8192 }; /* 8kb */
inline constexpr int BUFFER_SIZE { 32768 }; /* this is to match nginx */

using Buffer = std::array<char, BUFFER_SIZE>;

enum class FileDescriptorError
{
    Closed,
    ReadError,
};

/* struct that represents a fd */
struct FileDescriptor
{
    int                             file_descriptor_     {};
    int                             unread_bytes_count_  {};
    char*                           next_byte_           {};
    Buffer                          buffer_              {};

    explicit FileDescriptor(const int file_descriptor)
    {
        file_descriptor_     = file_descriptor;
        unread_bytes_count_  = 0;
        next_byte_           = buffer_.data();
    }

    FileDescriptor(const FileDescriptor&) = delete;
    FileDescriptor& operator=(const FileDescriptor&) = delete;

    ~FileDescriptor()
    {
        if (file_descriptor_ >= 0) { ::close(file_descriptor_); }
    }

    /**
     * reads n bytes from data.file_descriptor to user_buffer
     *
     * @param user_buffer the buffer that will be written to from the fd
     * @param n the number of bytes that will be read from the fd buffer
     * @return the number of bytes read (-1 if read error)
     */
    std::expected<std::size_t, FileDescriptorError>
    read(char* user_buffer, const size_t n)
    {
        while (unread_bytes_count_ <= 0) /* fill the buffer */
        {
            unread_bytes_count_ = ::read(file_descriptor_,
                buffer_.data(), buffer_.size());

            if (unread_bytes_count_ < 0)
            {
                const int error_code { errno };
                if (error_code != EINTR)
                {
                    std::cerr << "buffer read error: " << strerror(error_code)
                        << std::endl;

                    return std::unexpected(FileDescriptorError::ReadError);
                }
            }
            else if (unread_bytes_count_ == 0) /* EOF */
            {
                return std::unexpected(FileDescriptorError::Closed);
            }
            else
            {
                next_byte_ = buffer_.data();
            }
        }

        /* copy data from data buffer to buffer */
        int bytes_read = std::min(static_cast<int>(n), unread_bytes_count_);
        std::memcpy(user_buffer, next_byte_, bytes_read);

        /* set next byte to end of buffer and decrement the unread bytes */
        next_byte_ += bytes_read;
        unread_bytes_count_ -= bytes_read;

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
    std::expected<std::size_t, FileDescriptorError>
    readline(char* user_buffer, size_t max_length = MAX_LINE)
    {

        size_t                                          i;
        std::expected<std::size_t, FileDescriptorError> read_count;
        char                                            c;

        /* read 1 byte at a time until max_length bytes read, EOF or \n */
        for (i = 1; i < max_length; ++i)
        {
            if ((read_count = read(&c, 1)) == 1)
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
     * @param file_descriptor the fd where the bytes will be writen too
     * @param user_buffer the bytes that will be written to fd
     * @param num_bytes the number of bytes being written
     * @return the number of bytes written (negative if error)
     */
    ssize_t write(char* user_buffer, std::size_t num_bytes)
    {
        std::size_t remaining_bytes { num_bytes };
        ssize_t bytes_written {};
        char* buffer_ptr { user_buffer };

        /* write until no remaining bytes */
        while (remaining_bytes > 0)
        {
            if ((bytes_written =
                ::write(file_descriptor_, buffer_ptr, remaining_bytes)) <= 0)
            { /* an error occured while writing */

                /* if sig interrupt, rewrite */
                if (errno == EINTR)
                {
                    return 0;
                }

                /* otherwise fail */
                return -1;
            }

            /* decrement bytes */
            remaining_bytes -= bytes_written;
            buffer_ptr += bytes_written;
        }

        /* return bytes written */
        return static_cast<ssize_t>(num_bytes);
    }
};