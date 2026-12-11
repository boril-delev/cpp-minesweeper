#include "string.h"

int cmp(const char* str1, const char* str2) {
    while (*str1 != '\0' && *str2 != '\0') {
        if (*str1 < *str2) {
            return -1;
        } else if (*str1 > *str2) {
            return 1;
        }
        str1++;
        str2++;
    }
    if (*str1 == *str2) {
        return 0;
    }
    return *str1 == '\0' ? -1 : 1;
}
