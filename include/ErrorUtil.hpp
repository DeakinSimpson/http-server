//
// Created by Deakin Simpson on 17/12/2026.
//

#pragma once
#include <iostream>
#include <string_view>

template <typename ExceptionType>
void cerr_throw(const std::string_view error_msg)
{
    std::cerr << error_msg << std::endl;
    throw ExceptionType(std::string(error_msg));
}
