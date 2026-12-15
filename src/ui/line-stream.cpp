/**
 *
 * Solution to course project # 4
 * Introduction to programming course
 * Faculty of Mathematics and Informatics of Sofia University
 * Winter semester 2026/2027
 *
 * @author Boril Delev
 * @idnumber 5MI0600694
 * @compiler GCC
 *
 * Implements some functions for processing the input including reading a word and a number.
 *
 */

#include "ui/line-stream.h"
#include "lib/error.h"

#include <iostream>

void copy(char* dst, const char* src) {
    while (*src != '\0') {
        *dst = *src;
        dst++;
        src++;
    }
    *dst = '\0';
}

int lsNew(LineStream& ls) {
    char* line = new char[MAX_LINE_LEN + 1]{};
    std::cin.getline(line, MAX_LINE_LEN + 1);
    if (std::cin.fail()) {
        delete[] line;
        if (std::cin.eof()) {
            return ERR_LS_UNEXPECTED_EOF;
        }
        // The line is too long - clear the error and discard the rest of the line.
        std::cin.clear();
        char c;
        while (std::cin.get(c) && c != '\n') {
            // Skip the characters until the end of the line.
        }
        return ERR_LS_LINE_TOO_LONG;
    }
    ls.line = line;
    ls.cursor = ls.line;
    return ERR_NONE;
}
void lsNewFromStr(LineStream& ls, const char* str) {
    char* line = new char[MAX_LINE_LEN + 1]{};
    copy(line, str);
    ls.line = line;
    ls.cursor = ls.line;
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

bool lsIsAtEnd(LineStream ls) {
    return *ls.cursor == '\0';
}
bool lsIsAtInt(LineStream ls) {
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
    if (!lsIsAtInt(ls)) {
        return ERR_LS_NOT_A_NUM;
    }
    int result = 0;
    bool tooLarge = false;
    while (isDigit(*ls.cursor)) {
        if (!tooLarge) {
            result = result * 10 + toDigit(*ls.cursor);
            tooLarge |= result > MAX_SCANNED_INT;
        }
        ls.cursor++;
    }
    if (tooLarge) {
        return ERR_LS_NUM_TOO_LARGE;
    }
    if (*ls.cursor == ' ' || *ls.cursor == '\0') {
        num = result;
        return ERR_NONE;
    }
    return ERR_LS_TRAIL_AFTER_NUM;
}
