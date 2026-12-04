//
// Created by Deakin Simpson on 4/12/2026.
//

#pragma once
#include <array>

inline constexpr int BUFFER_SIZE { 32768 }; /* this is to match nginx */
using BufferBytes = std::array<char, BUFFER_SIZE>;

struct Buffer
{
    BufferBytes     bytes_              {};
    int             unread_bytes_count_ { 0 };
    char*           next_byte_          { bytes_.data() };
};