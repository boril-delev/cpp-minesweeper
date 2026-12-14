#include "ui/line-stream.h"
#include "lib/error.h"

#include <iostream>

int lsNew(LineStream& ls) {
    char* line = new char[MAX_LINE_LEN + 1]{};
    std::cin.getline(line, MAX_LINE_LEN + 1);
    if (std::cin.fail()) {
        delete[] line;
        return std::cin.eof() ? ERR_LS_UNEXPECTED_EOF : ERR_LS_LINE_TOO_LONG;
    }
    ls = {line, line};
    return ERR_NONE;
}
void lsDel(LineStream& ls) {
    delete[] ls.line;
}

bool isDigit(char c) {
    return '0' <= c && c <= '9';
}
int toDigit(char c) {
    return c - '0';
}

bool lsIsAtEnd(const LineStream& ls) {
    return *ls.cursor == '\0';
}
bool lsIsAtInt(const LineStream& ls) {
    return isDigit(*ls.cursor);
}

bool lsSkipSpace(LineStream& ls) {
    bool result = *ls.cursor == ' ';
    while (*ls.cursor == ' ') {
        ls.cursor++;
    }
    return result;
}
bool lsSkipWord(LineStream& ls, const char* word) {
    char* cursorCopy = ls.cursor;
    while (*cursorCopy != '\0' && *word != '\0') {
        if (*cursorCopy != *word) {
            break;
        }
        cursorCopy++;
        word++;
    }
    if (*word == '\0' && (*cursorCopy == ' ' || *cursorCopy == '\0')) {
        ls.cursor = cursorCopy;
        return true;
    }
    return false;
}

int lsScanInt(LineStream& ls, int& num) {
    int result = 0;
    bool overflow = false;
    if (!lsIsAtInt(ls)) {
        return ERR_LS_NOT_A_NUM;
    }
    while (isDigit(*ls.cursor)) {
        int newResult = result * 10 + toDigit(*ls.cursor);
        overflow |= result > newResult;
        result = newResult;
        ls.cursor++;
    }
    if (overflow) {
        return ERR_LS_NUM_TOO_LARGE;
    }
    if (*ls.cursor == ' ' || *ls.cursor == '\0') {
        num = result;
        return ERR_NONE;
    }
    return ERR_LS_TRAIL_AFTER_NUM;
}
