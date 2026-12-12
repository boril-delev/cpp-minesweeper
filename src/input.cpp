#include "input.h"
#include "error.h"

#include <iostream>

int lsNew(LineStream& ls) {
    char* line = new char[MAX_LINE_LEN + 1]{};
    std::cin.getline(line, MAX_LINE_LEN + 1);
    if (std::cin.fail()) {
        delete[] line;
        return std::cin.eof() ? ERR_LS_UNEXPECTED_EOF : ERR_LS_LINE_TOO_LONG;
    }
    ls = {line, 0};
    return ERR_NONE;
}
void lsDel(LineStream& ls) {
    delete[] ls.line;
}

int matchLen(const char* input, const char* pattern) {
    int index = 0;
    while (input[index] != '\0' && pattern[index] != '\0') {
        if (input[index] != pattern[index]) {
            break;
        }
        index++;
    }
    return index;
}
bool lsExpect(const LineStream& ls, const char* pattern) {
    int len = matchLen(ls.line + ls.index, pattern);
    return pattern[len] == '\0';
}
bool lsExpectEof(const LineStream& ls) {
    return ls.line[ls.index] == '\0';
}
bool lsSkip(LineStream& ls, const char* pattern) {
    int len = matchLen(ls.line + ls.index, pattern);
    if (pattern[len] != '\0') {
        return false;
    }
    ls.index += len;
    return true;
}

bool isDigit(char c) {
    return '0' <= c && c <= '9';
}
unsigned int toDigit(char c) {
    return c - '0';
}
int lsScanUInt(LineStream& ls, unsigned int& num) {
    if (!isDigit(ls.line[ls.index])) {
        return ERR_LS_NOT_A_NUM;
    }
    unsigned int result = 0;
    int err = ERR_NONE;
    while (isDigit(ls.line[ls.index])) {
        unsigned int newResult = result * 10 + toDigit(ls.line[ls.index]);
        // overflow
        if (result > newResult) {
            err = ERR_LS_NUM_TOO_LARGE;
        }
        result = newResult;
        ls.index++;
    }
    if (err == ERR_NONE) {
        num = result;
    }
    return err;
}
