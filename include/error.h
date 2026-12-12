#pragma once

struct Error {
    const char* msg;
};

const Error NO_ERROR = {""};

// If `msg` is not empty.
bool isError(const Error& err);
