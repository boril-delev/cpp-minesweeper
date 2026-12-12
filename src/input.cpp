#include "input.h"
#include "constants.h"

#include <iostream>

LineStream lsNew(bool& eof, bool& lineTooLong) {
    LineStream ls = {new char[MAX_LINE_LEN + 1]{}, 0};
    std::cin.getline(ls.line, MAX_LINE_LEN + 1);
    if (std::cin.fail()) {
        if (std::cin.eof()) {
            eof = true;
        } else {
            lineTooLong = true;
        }
    }
    return ls;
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
unsigned int lsScanUInt(LineStream& ls, bool& notANum, bool& tooLarge) {
    if (!isDigit(ls.line[ls.index])) {
        notANum = true;
        return 0;
    }
    unsigned int num = 0;
    while (isDigit(ls.line[ls.index])) {
        unsigned int newNum = num * 10 + toDigit(ls.line[ls.index]);
        // overflow
        if (newNum < num) {
            tooLarge = true;
            return 0;
        }
        num = newNum;
        ls.index++;
    }
    return num;
}
