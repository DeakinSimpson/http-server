//
// Created by Deakin Simpson on 4/12/2026.
//

#pragma once

enum class FileDescriptorError
{
    Closed,
    ReadError,
    InterSysCall, /* interupted system call */
};
