#include "error.h"

bool isError(const Error& err) {
    return *err.msg != '\0';
}
