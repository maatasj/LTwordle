#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>
#include <string.h>

#include "utfConversion.h"

#define WORDS_FILE_NAME "../assets/5-letter-lithuanian-words-list.txt"
#define WORD_LENGTH 5
#define WORD_SIZE (WORD_LENGTH + 1)
#define ATTEMPT_COUNT 6
#define RAW_BUF_SIZE 32

// --- Core game functions ---

long getFileSize(FILE *filePtr) {
    if (filePtr == NULL)
        return -1;

    long currentPos = ftell(filePtr);
    if (currentPos == -1)
        return -1;

    if (fseek(filePtr, 0, SEEK_END) != 0)
        return -1;

    long size = ftell(filePtr);
    fseek(filePtr, currentPos, SEEK_SET);
    return size;
}

int getWordCount(FILE *filePtr) {
    if (filePtr == NULL)
        return 0;

    int count = 0;
    char buf[RAW_BUF_SIZE];
    utf8char tempWord[WORD_LENGTH];

    fseek(filePtr, 0, SEEK_SET);
    while (fscanf(filePtr, "%31s", buf) == 1) {
        // Skip UTF-8 BOM if present at the very beginning of the file
        const char *wordPtr = buf;
        if (count == 0 && (unsigned char)buf[0] == 0xEF &&
            (unsigned char)buf[1] == 0xBB && (unsigned char)buf[2] == 0xBF) {
            wordPtr += 3;
        }

        if (utf8ToArray(wordPtr, tempWord, WORD_LENGTH) == WORD_LENGTH) {
            ++count;
        }
    }

    return count;
}

utf8char (*getWordListData(FILE *filePtr, int *outCount))[WORD_LENGTH] {
    *outCount = getWordCount(filePtr);
    if (*outCount == 0)
        return NULL;

    utf8char (*list)[WORD_LENGTH] = calloc(*outCount, sizeof(*list));
    if (list == NULL)
        return NULL;

    int count = 0;
    char buf[RAW_BUF_SIZE];

    fseek(filePtr, 0, SEEK_SET);
    while (fscanf(filePtr, "%31s", buf) == 1 && count < *outCount) {
        const char *wordPtr = buf;
        if (count == 0 && (unsigned char)buf[0] == 0xEF &&
            (unsigned char)buf[1] == 0xBB && (unsigned char)buf[2] == 0xBF) {
            wordPtr += 3;
        }

        if (utf8ToArray(wordPtr, list[count], WORD_LENGTH) == WORD_LENGTH) {
            ++count;
        }
    }

    return list;
}

void compareWords(char *outputComp, const utf8char *inputWord, const utf8char *correctWord) {
    char inputComp[WORD_SIZE];
    memcpy(inputComp, ".....", WORD_SIZE);
    memcpy(outputComp, ".....", WORD_SIZE);

    for (int i = 0; i < WORD_LENGTH; ++i) {
        if (inputWord[i] == correctWord[i]) {
            inputComp[i] = 'g';
            outputComp[i] = 'g';
        }
    }
    for (int i = 0; i < WORD_LENGTH; ++i) {
        if (outputComp[i] != '.')
            continue;

        for (int j = 0; j < WORD_LENGTH; ++j) {
            if (inputComp[j] != '.')
                continue;

            if (inputWord[i] == correctWord[j]) {
                outputComp[i] = 'y';
                inputComp[j] = 'y';
                break;
            }
        }
    }
}

bool isWord(const utf8char *word, const utf8char (*wordList)[WORD_LENGTH], const int wordCount) {
    for (int i = 0; i < wordCount; ++i) {
        if (memcmp(word, wordList[i], WORD_LENGTH * sizeof(utf8char)) == 0) {
            return true;
        }
    }
    return false;
}

int main(void) {
    initUtf8Console();

    // Data extraction, Initialization
    FILE *dataBasePtr = fopen(WORDS_FILE_NAME, "rb");
    if (!dataBasePtr) {
        printf("The file was not found!\n");
        return 1;
    }

    long dataBaseSize = getFileSize(dataBasePtr);
    printf("File size: %ld bytes\n", dataBaseSize);

    int wordCount = 0;
    utf8char (*wordList)[WORD_LENGTH] = getWordListData(dataBasePtr, &wordCount);
    fclose(dataBasePtr);

    if (wordList == NULL || wordCount == 0) {
        printf("No valid 5-letter words found!\n");
        return 1;
    }

    // GameLoop
    srand(time(NULL));

    utf8char *correctWord = wordList[rand() % wordCount];
    utf8char inputWord[WORD_LENGTH];
    char rawInput[RAW_BUF_SIZE];
    char comparisonWord[WORD_SIZE];

    int result = 0; // 0 - continue, 1 - win, 2 - loss

    printf("Type %d letter word (you have %d attempts)\n", WORD_LENGTH, ATTEMPT_COUNT);
    for (int i = 0; i < ATTEMPT_COUNT; ++i) {
        if (result != 0)
            break;

        printf("#%d: ", i + 1);
        if (scanf("%31s", rawInput) != 1)
            break;

        // Clear the remaining characters in the input buffer if the user entered a longer string
        int c;
        while ((c = getchar()) != '\n' && c != EOF)
            ;

        if (utf8ToArray(rawInput, inputWord, WORD_LENGTH) != WORD_LENGTH || !isWord(inputWord, wordList, wordCount)) {
            printf("There's no such word!\n");
            --i;
            continue;
        }

        compareWords(comparisonWord, inputWord, correctWord);
        printf("%s\n", comparisonWord);

        if (memcmp(inputWord, correctWord, WORD_LENGTH * sizeof(utf8char)) == 0) {
            result = 1;
        }
    }

    if (result != 1)
        result = 2;

    if (result == 1) {
        printf("You win!\n");
    } else {
        printf("You lose!\n");
        printf("The word was: \"");
        printUtf8Array(correctWord, WORD_LENGTH);
        printf("\"\n");
    }

    free(wordList);
    return 0;
}