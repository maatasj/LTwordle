#ifndef WORDLE_H
#define WORDLE_H

#include <stdbool.h>
#include <stdio.h>

#include "utfConversion.h"

#define WORDS_FILE_NAME "../assets/5-letter-lithuanian-words-list.txt"
#define WORD_LENGTH 5
#define WORD_SIZE (WORD_LENGTH + 1)
#define ATTEMPT_COUNT 6
#define RAW_BUF_SIZE 32

// Returns the size of an open file in bytes, or -1 on error.
long getFileSize(FILE *filePtr);

// Counts valid UTF-8 words of WORD_LENGTH characters in the file.
int getWordCount(FILE *filePtr);

// Allocates and loads valid WORD_LENGTH words from the file into a heap array.
utf8char (*getWordListData(FILE *filePtr, int *outCount))[WORD_LENGTH];

// Compares inputWord against correctWord and writes 'g', 'y', or '.' to outputComp.
void compareWords(char *outputComp, const utf8char *inputWord, const utf8char *correctWord);

// Returns true if word exists in wordList.
bool isWord(const utf8char *word, const utf8char (*wordList)[WORD_LENGTH], int wordCount);

#endif