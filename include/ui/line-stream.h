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
 * Contains `LineStream` (an iterator over a line of input). It also defines some functions for
 * processing the input including reading a word and a number.
 *
 */

#pragma once

// Represents a line of input with a cursor pointing at a character in it.
struct LineStream {
    char* line;
    char* cursor;
};

// Returns:
// - `ERR_LS_LINE_TOO_LONG` if the line length exceeds `MAX_LINE_LEN`.
// - `ERR_LS_UNEXPECTED_EOF` if the input in `std::cin` ends.
// - `ERR_NONE` otherwise.
int lsNew(LineStream& ls);
void lsNewFromStr(LineStream& ls, const char* str);
void lsDel(LineStream& ls);

bool lsIsAtEnd(LineStream ls);
bool lsIsAtInt(LineStream ls);

// Returns `false` if the next character in the stream is not `' '`. Otherwise, it moves the line
// stream until it reaches a character which is not `' '` and returns `true`.
bool lsSkipSpace(LineStream& ls);
// Returns `false` if the next characters in the stream do not match the word's or the character
// after that is not `' '` or `'\0'`. Otherwise, it moves the stream by the length of the word and
// returns `true`.
bool lsSkipWord(LineStream& ls, const char* word);

// Returns:
// - `ERR_LS_NOT_A_NUM` if the current character is not a digit.
// - `ERR_LS_NUM_TOO_LARGE` if the number exceeds `MAX_SCANNED_INT`.
// - `ERR_LS_TRAIL_AFTER_NUM` unless the character after the number is `' '` or `'\0'`.
// - `ERR_NONE` otherwise.
int lsScanInt(LineStream& ls, int& num);
