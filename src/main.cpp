#include "input.h"

#include <iostream>

int main() {
    bool eof = false;
    bool lineTooLong = false;
    LineStream ls = lsNew(eof, lineTooLong);
    std::cout << eof << " " << lineTooLong << '\n';
    std::cout << "expect \"hi\": " << lsExpect(ls, "hi") << '\n';
    std::cout << "skip \"hi\": " << lsSkip(ls, "hi") << '\n';
    std::cout << "current char: " << +ls.line[ls.index] << '\n';
    std::cout << "end of file: " << lsExpectEof(ls) << '\n';
    lsDel(ls);
    return 0;
}
