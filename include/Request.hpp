//
// Created by Deakin Simpson on 4/12/2026.
//

#pragma once
#include <variant>

#include "FileDescriptorError.hpp"
#include "HTTP.hpp"

using RequestError = std::variant<FileDescriptorError, http_server::http::HttpError>;
