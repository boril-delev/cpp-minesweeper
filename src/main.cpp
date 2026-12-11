#include "string.h"

#include <iostream>

int main() {
    std::cout << cmp("abc", "ab") << " " << "1" << '\n';
    std::cout << cmp("ab", "abc") << " " << "-1" << '\n';
    std::cout << cmp("abb", "acc") << " " << "-1" << '\n';
    std::cout << cmp("acc", "abb") << " " << "1" << '\n';
    std::cout << cmp("abb", "abb") << " " << "0" << '\n';
    std::cout << cmp("abb", "ac") << " " << "-1" << '\n';
    std::cout << cmp("ac", "abb") << " " << "1" << '\n';
    std::cout << cmp("ab", "acc") << " " << "-1" << '\n';
    std::cout << cmp("acc", "ab") << " " << "1" << '\n';
    return 0;
}
