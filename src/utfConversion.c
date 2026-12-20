#include "utfConversion.h"

void initUtf8Console() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
}

utf8char toLowerUtf8(utf8char cp) {
    // Basic Latin (A-Z)
    if (cp >= 'A' && cp <= 'Z')
        return cp + ('a' - 'A');

    // Cyrillic (А-Я, Ё)
    if (cp >= 0x0410 && cp <= 0x042F)
        return cp + 0x20;
    if (cp == 0x0401)
        return 0x0451;

    // Lithuanian uppercase letters (offset +1 to lowercase in Unicode)
    switch (cp) {
        case 0x0104: // Ą -> ą
        case 0x010C: // Č -> č
        case 0x0118: // Ę -> ę
        case 0x0116: // Ė -> ė
        case 0x012E: // Į -> į
        case 0x0160: // Š -> š
        case 0x0172: // Ų -> ų
        case 0x016A: // Ū -> ū
        case 0x017D: // Ž -> ž
            return cp + 1;
        default:
            return cp;
    }
}

utf8char nextUtf8Char(const char **str) {
    const unsigned char *s = (const unsigned char *)(*str);
    if (*s == 0)
        return 0;

    if ((*s & 0x80) == 0) { // 1 byte (ASCII)
        (*str) += 1;
        return s[0];
    } else if ((*s & 0xE0) == 0xC0) { // 2 bytes
        if ((s[1] & 0xC0) != 0x80) {
            (*str) += 1;
            return 0;
        }
        (*str) += 2;
        return ((s[0] & 0x1F) << 6) | (s[1] & 0x3F);
    } else if ((*s & 0xF0) == 0xE0) { // 3 bytes
        if ((s[1] & 0xC0) != 0x80 || (s[2] & 0xC0) != 0x80) {
            (*str) += 1;
            return 0;
        }
        (*str) += 3;
        return ((s[0] & 0x0F) << 12) | ((s[1] & 0x3F) << 6) | (s[2] & 0x3F);
    } else if ((*s & 0xF8) == 0xF0) { // 4 bytes
        if ((s[1] & 0xC0) != 0x80 || (s[2] & 0xC0) != 0x80 || (s[3] & 0xC0) != 0x80) {
            (*str) += 1;
            return 0;
        }
        (*str) += 4;
        return ((s[0] & 0x07) << 18) | ((s[1] & 0x3F) << 12) | ((s[2] & 0x3F) << 6) | (s[3] & 0x3F);
    }

    (*str) += 1;
    return 0;
}

int utf8ToArray(const char *utf8Str, utf8char *outArr, int maxLen) {
    const char *ptr = utf8Str;
    int count = 0;

    while (*ptr != '\0') {
        utf8char cp = nextUtf8Char(&ptr);
        if (cp == 0)
            return -1; // Encoding error
        if (count >= maxLen)
            return -1; // Buffer overflow

        outArr[count++] = toLowerUtf8(cp);
    }
    return count;
}

void printUtf8Char(utf8char cp) {
    if (cp <= 0x7F) {
        putchar(cp);
    } else if (cp <= 0x7FF) {
        putchar(0xC0 | (cp >> 6));
        putchar(0x80 | (cp & 0x3F));
    } else if (cp <= 0xFFFF) {
        putchar(0xE0 | (cp >> 12));
        putchar(0x80 | ((cp >> 6) & 0x3F));
        putchar(0x80 | (cp & 0x3F));
    } else if (cp <= 0x10FFFF) {
        putchar(0xF0 | (cp >> 18));
        putchar(0x80 | ((cp >> 12) & 0x3F));
        putchar(0x80 | ((cp >> 6) & 0x3F));
        putchar(0x80 | (cp & 0x3F));
    }
}

void printUtf8Array(const utf8char *arr, int len) {
    for (int i = 0; i < len; ++i) {
        printUtf8Char(arr[i]);
    }
}