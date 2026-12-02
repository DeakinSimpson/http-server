//
// Created by Deakin Simpson on 2/12/2026.
//

// #include "../include/FileDescriptor.hpp"
// #include <stdexcept>
// #include <unistd.h>
//
// FileDescriptor(const int file_descriptor)
// {
//     fd_                 = file_descriptor;
//     unread_bytes_count  = 0;
//     next_byte           = buffer.data();
// }
//
// ~FileDescriptor()
// {
//     if (close(fd_) != 0)
//     {
//         /* this will terminate the application */
//         throw std::runtime_error("Failed to close file descriptor");
//     }
// }
