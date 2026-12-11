#include "input.h"

#include <iostream>

LineStream createLineStream(bool& endOfFile, bool& lineTooLong) {
    LineStream ls = {new char[MAX_LINE_LEN + 1]{}};
    std::cin.getline(ls.line, MAX_LINE_LEN + 1);
    if (std::cin.fail()) {
        if (std::cin.eof()) {
            endOfFile = true;
        } else {
            lineTooLong = true;
        }
        return {nullptr};
    }
    return ls;
}
void deleteLineStream(LineStream& ls) {
    delete[] ls.line;
}

bool match(char*& input, const char* pattern) {
    while (*input != '\0' && *pattern != '\0') {
        if (*input != *pattern) {
            return false;
        }
        input++;
        pattern++;
    }
    return *pattern == '\0';
}
bool expect(const LineStream& ls, const char* pattern) {
    char* pline = ls.line;
    return match(pline, pattern);
}
bool expectEndOfFile(const LineStream& ls) {
    return *ls.line == '\0';
}
bool skip(LineStream& ls, const char* pattern) {
    char* pline = ls.line;
    if (!match(pline, pattern)) {
        return false;
    }
    ls.line = pline;
    return true;
}

bool isDigit(char c) {
    return '0' <= c && c <= '9';
}
unsigned int toDigit(char c) {
    return c - '0';
}
unsigned int scanUInt(LineStream& ls, bool& notANumber, bool& tooLarge) {
    if (!isDigit(*ls.line)) {
        notANumber = true;
        return 0;
    }
    unsigned int num = 0;
    while (isDigit(*ls.line)) {
        unsigned int newNum = num * 10 + toDigit(*ls.line);
        // overflow
        if (newNum < num) {
            tooLarge = true;
            return 0;
        }
        num = newNum;
        ls.line++;
    }
    return num;
}
