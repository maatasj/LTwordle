#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "utfConversion.h"
#include "wordle.h"

int main(void) {
  initUtf8Console();

  FILE* dataBasePtr = fopen(WORDS_FILE_NAME, "rb");
  if (!dataBasePtr) {
    printf("The file was not found!\n");
    return 1;
  }

  long dataBaseSize = getFileSize(dataBasePtr);
  printf("File size: %ld bytes\n", dataBaseSize);

  int wordCount = 0;
  utf8char(*wordList)[WORD_LENGTH] = getWordListData(dataBasePtr, &wordCount);
  fclose(dataBasePtr);

  if (wordList == NULL || wordCount == 0) {
    printf("No valid 5-letter words found!\n");
    return 1;
  }

  srand((unsigned int)time(NULL));

  utf8char* correctWord = wordList[(size_t)rand() % (size_t)wordCount];
  utf8char inputWord[WORD_LENGTH];
  char rawInput[RAW_BUF_SIZE];
  char comparisonWord[WORD_SIZE];

  int result = 0; // 0 - continue, 1 - win, 2 - loss

  printf("Type %d letter word (you have %d attempts)\n", WORD_LENGTH,
         ATTEMPT_COUNT);
  for (int i = 0; i < ATTEMPT_COUNT; ++i) {
    if (result != 0)
      break;

    printf("#%d: ", i + 1);
    if (scanf("%31s", rawInput) != 1)
      break;

    int c;
    while ((c = getchar()) != '\n' && c != EOF)
      ;

    if (utf8ToArray(rawInput, inputWord, WORD_LENGTH) != WORD_LENGTH ||
        !isWord(inputWord, wordList, wordCount)) {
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