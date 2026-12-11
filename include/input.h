#pragma once

const int MAX_LINE_LEN = 1000;

struct LineStream {
    char* line;
    int index;
};

LineStream lsNew(bool& eof, bool& lineTooLong);
void lsDel(LineStream& ls);

bool lsExpect(const LineStream& ls, const char* pattern);
bool lsExpectEof(const LineStream& ls);
bool lsSkip(LineStream& ls, const char* pattern);

unsigned int lsScanUInt(LineStream& ls, bool& notANum, bool& tooLarge);
