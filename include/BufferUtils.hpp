//
// Created by Deakin Simpson on 4/12/2026.
//

#pragma once
#include <cstddef>
#include <expected>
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
inline std::size_t trim_crlf(char* buffer, size_t length);

/**
 * reads n bytes from data.file_descriptor to user_buffer
 *
 * @param output_buffer the buffer that will be written to from the fd
 * @param n the number of bytes that will be read from the fd buffer
 * @return the number of bytes read (-1 if read error)
 */
inline std::expected<std::size_t, FileDescriptorError>
read(FileDescriptor& fd, Buffer& buffer, char* output_buffer, const size_t n);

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
readline(FileDescriptor& fd, Buffer& buffer, char* user_buffer,
    size_t max_length = MAX_LINE);

/**
 *
 * @param fd the fd where the bytes will be writen too
 * @param input_buffer the bytes that will be written to fd
 * @param input_buffer_num_bytes the number of bytes being written
 * @return the number of bytes written (negative if error)
 */
inline std::expected<std::size_t, FileDescriptorError> write(
    FileDescriptor& fd, char* input_buffer, std::size_t input_buffer_num_bytes);