#pragma once

struct LineStream {
    char* line;
    int index;
};

// Returns `ERR_NONE`, `ERR_LS_LINE_TOO_LONG` or `ERR_LS_UNEXPECTED_EOF`.
int lsNew(LineStream& ls);
void lsDel(LineStream& ls);

// Returns true if the following characters in a stream are equal to `pattern`.
bool lsExpect(const LineStream& ls, const char* pattern);
// Returns true if the the following character in a stream is '\0'.
bool lsExpectEnd(const LineStream& ls);

// Returns the same as `lsExpect`. If it's true, it also moves the stream by the length of `pattern`.
bool lsSkip(LineStream& ls, const char* pattern);
// If the next character is not space, returns false. Otherwise, it moves past all consecutive spaces and returns true.
bool lsSkipSpace(LineStream& ls);

bool lsExpectInt(const LineStream& ls);
// Reads an unsigned integer from a stream and stores it in `num`.
// Returns `ERR_NONE`, `ERR_LS_NOT_A_NUM` or `ERR_LS_NUM_TOO_LARGE`.
int lsScanInt(LineStream& ls, int& num);
