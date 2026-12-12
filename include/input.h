#pragma once

const int MAX_LINE_LEN = 1000;

struct LineStream {
    char* line;
    int index;
};

LineStream lsNew(bool& eof, bool& lineTooLong);
void lsDel(LineStream& ls);

// Returns true if the following characters in a stream are equal to `pattern`.
bool lsExpect(const LineStream& ls, const char* pattern);
// Returns true if the the following character in a stream is '\0'.
bool lsExpectEof(const LineStream& ls);
// Returns the same as `lsExpect`. If it's true, it also moves the stream by the length of `pattern`.
bool lsSkip(LineStream& ls, const char* pattern);

// Reads an unsigned integer from a stream.
unsigned int lsScanUInt(LineStream& ls, bool& notANum, bool& tooLarge);
