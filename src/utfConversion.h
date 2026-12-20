#ifndef UTF_CONVERSION_H
#define UTF_CONVERSION_H

#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>

#ifdef _WIN32
#include <windows.h>
#endif

typedef uint32_t utf8char;

// Configures console for UTF-8 input/output on Windows (no-op on other OS)
void initUtf8Console();

// Converts Latin, Lithuanian, and Cyrillic Unicode characters to lowercase
utf8char toLowerUtf8(utf8char cp);

// Extracts a single UTF-8 character from the string and advances the pointer
utf8char nextUtf8Char(const char **str);

// Converts a UTF-8 string into an array of lowercase Unicode code points.
// Returns the number of extracted characters, or -1 on encoding error / buffer overflow.
int utf8ToArray(const char *utf8Str, utf8char *outArr, int maxLen);

// Prints a single Unicode code point as UTF-8
void printUtf8Char(utf8char cp);

// Prints an array of Unicode code points of given length as UTF-8
void printUtf8Array(const utf8char *arr, int len);

#endif