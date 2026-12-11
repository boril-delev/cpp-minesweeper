#include "input.h"

#include <iostream>

int main() {
    bool endOfFile = false;
    bool lineTooLong = false;
    LineStream ls = createLineStream(endOfFile, lineTooLong);
    std::cout << endOfFile << " " << lineTooLong << '\n';
    std::cout << "expect \"hi\": " << expect(ls, "hi") << '\n';
    std::cout << "skip \"hi\": " << skip(ls, "hi") << '\n';
    std::cout << "current char: " << +ls.line[ls.index] << '\n';
    std::cout << "end of file: " << expectEndOfFile(ls) << '\n';
    deleteLineStream(ls);
    return 0;
}
