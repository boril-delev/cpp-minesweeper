#pragma once

const int MAX_LINE_LEN = 1000;

struct LineStream {
    char* line;
    int index;
};

LineStream createLineStream(bool& endOfFile, bool& lineTooLong);
void deleteLineStream(LineStream& ls);

bool expect(const LineStream& ls, const char* pattern);
bool expectEndOfFile(const LineStream& ls);
bool skip(LineStream& ls, const char* pattern);

unsigned int scanUInt(LineStream& ls, bool& notANumber, bool& tooLarge);
