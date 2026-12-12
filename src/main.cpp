#include "input.h"
#include "error.h"

#include <iostream>

int main() {
    LineStream ls;
    switch (lsNew(ls)) {
    case ERR_NONE:
        std::cout << "no error" << '\n';
        break;
    case ERR_LS_UNEXPECTED_EOF:
        std::cout << "Error: Unexpected end of input." << '\n';
        break;
    case ERR_LS_LINE_TOO_LONG:
        std::cout << "Error: Line is too long." << '\n';
        break;
    }
    std::cout << "expect \"hi\": " << lsExpect(ls, "hi") << '\n';
    std::cout << "skip \"hi\": " << lsSkip(ls, "hi") << '\n';
    std::cout << "current char: " << +ls.line[ls.index] << '\n';
    std::cout << "end of file: " << lsExpectEof(ls) << '\n';
    lsDel(ls);
    return 0;
}
