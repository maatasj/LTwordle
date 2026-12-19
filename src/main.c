#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>
#include <time.h>
#include <string.h>
#include <ctype.h>

#ifdef _WIN32
#include <windows.h>
#endif

#define WORDS_FILE_NAME "../assets/5-letter-lithuanian-words-list.txt"
#define WORD_LENGTH 5
#define WORD_SIZE (WORD_LENGTH + 1)
#define ATTEMPT_COUNT 6
#define RAW_BUF_SIZE 32

// --- Helper functions for UTF-8 and Lithuanian alphabet ---

// Converts Latin and Lithuanian Unicode characters to lowercase
uint32_t toLowerLithuanian(uint32_t cp) {
    if (cp >= 'A' && cp <= 'Z') {
        return cp + ('a' - 'A');
    }
    // In Unicode, uppercase Lithuanian letters are immediately followed by lowercase ones (offset +1)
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

// Extracts a single UTF-8 character from the string and advances the pointer
uint32_t nextUtf8Char(const char **str) {
    const unsigned char *s = (const unsigned char *)(*str);
    if (*s == 0)
        return 0;

    if ((*s & 0x80) == 0) { // 1 byte (ASCII)
        (*str) += 1;
        return s[0];
    } else if ((*s & 0xE0) == 0xC0) { // 2 bytes (Lithuanian letters, etc.)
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
        (*str) += 4;
        return ((s[0] & 0x07) << 18) | ((s[1] & 0x3F) << 12) | ((s[2] & 0x3F) << 6) | (s[3] & 0x3F);
    }

    (*str) += 1;
    return 0;
}

// Converts a UTF-8 string into an array of 5 lowercase Unicode code points.
// Returns true if the word has exactly WORD_LENGTH characters.
bool utf8ToWord(const char *utf8Str, uint32_t outWord[WORD_LENGTH]) {
    const char *ptr = utf8Str;
    int count = 0;

    while (*ptr != '\0') {
        uint32_t cp = nextUtf8Char(&ptr);
        if (cp == 0)
            return false; // Encoding error
        if (count < WORD_LENGTH) {
            outWord[count] = toLowerLithuanian(cp);
        }
        ++count;
    }
    return count == WORD_LENGTH;
}

// Prints a word from uint32_t code points back as UTF-8
void printUtf8Word(const uint32_t word[WORD_LENGTH]) {
    for (int i = 0; i < WORD_LENGTH; ++i) {
        uint32_t cp = word[i];
        if (cp <= 0x7F) {
            putchar(cp);
        } else if (cp <= 0x7FF) {
            putchar(0xC0 | (cp >> 6));
            putchar(0x80 | (cp & 0x3F));
        } else if (cp <= 0xFFFF) {
            putchar(0xE0 | (cp >> 12));
            putchar(0x80 | ((cp >> 6) & 0x3F));
            putchar(0x80 | (cp & 0x3F));
        }
    }
}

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
    uint32_t tempWord[WORD_LENGTH];

    fseek(filePtr, 0, SEEK_SET);
    while (fscanf(filePtr, "%31s", buf) == 1) {
        // Skip UTF-8 BOM if present at the very beginning of the file
        const char *wordPtr = buf;
        if (count == 0 && (unsigned char)buf[0] == 0xEF &&
            (unsigned char)buf[1] == 0xBB && (unsigned char)buf[2] == 0xBF) {
            wordPtr += 3;
        }

        if (utf8ToWord(wordPtr, tempWord)) {
            ++count;
        }
    }

    return count;
}

uint32_t (*getWordListData(FILE *filePtr, int *outCount))[WORD_LENGTH] {
    *outCount = getWordCount(filePtr);
    if (*outCount == 0)
        return NULL;

    uint32_t (*list)[WORD_LENGTH] = calloc(*outCount, sizeof(*list));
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

        if (utf8ToWord(wordPtr, list[count])) {
            ++count;
        }
    }

    return list;
}

void compareWords(char *outputComp, const uint32_t *inputWord, const uint32_t *correctWord) {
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

bool isWord(const uint32_t *word, const uint32_t (*wordList)[WORD_LENGTH], const int wordCount) {
    for (int i = 0; i < wordCount; ++i) {
        if (memcmp(word, wordList[i], WORD_LENGTH * sizeof(uint32_t)) == 0) {
            return true;
        }
    }
    return false;
}

int main(void) {
#ifdef _WIN32
    // Configure Windows console for proper UTF-8 input and output
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    // Data extraction, Initialization
    FILE *dataBasePtr = fopen(WORDS_FILE_NAME, "rb");
    if (!dataBasePtr) {
        printf("The file was not found!\n");
        return 1;
    }

    long dataBaseSize = getFileSize(dataBasePtr);
    printf("File size: %ld bytes\n", dataBaseSize);

    int wordCount = 0;
    uint32_t (*wordList)[WORD_LENGTH] = getWordListData(dataBasePtr, &wordCount);
    fclose(dataBasePtr);

    if (wordList == NULL || wordCount == 0) {
        printf("No valid 5-letter words found!\n");
        return 1;
    }

    // GameLoop
    srand(time(NULL));

    uint32_t *correctWord = wordList[rand() % wordCount];
    uint32_t inputWord[WORD_LENGTH];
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

        if (!utf8ToWord(rawInput, inputWord) || !isWord(inputWord, wordList, wordCount)) {
            printf("There's no such word!\n");
            --i;
            continue;
        }

        compareWords(comparisonWord, inputWord, correctWord);
        printf("%s\n", comparisonWord);

        if (memcmp(inputWord, correctWord, WORD_LENGTH * sizeof(uint32_t)) == 0) {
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
        printUtf8Word(correctWord);
        printf("\"\n");
    }

    free(wordList);
    return 0;
}