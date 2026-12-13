#pragma once

struct LineStream {
    char* line;
    char* cursor;
};

// Returns `ERR_NONE`, `ERR_LS_LINE_TOO_LONG` or `ERR_LS_UNEXPECTED_EOF`.
int lsNew(LineStream& ls);
void lsDel(LineStream& ls);

bool lsIsAtEnd(const LineStream& ls);
bool lsIsAtInt(const LineStream& ls);

bool lsSkipSpace(LineStream& ls);
bool lsSkipWord(LineStream& ls, const char* word);

int lsScanInt(LineStream& ls, int& num);
