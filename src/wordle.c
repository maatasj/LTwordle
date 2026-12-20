#include "wordle.h"

#include <stdlib.h>
#include <string.h>

long getFileSize(FILE* filePtr) {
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

int getWordCount(FILE* filePtr) {
  if (filePtr == NULL)
    return 0;

  int count = 0;
  char buf[RAW_BUF_SIZE];
  utf8char tempWord[WORD_LENGTH];

  fseek(filePtr, 0, SEEK_SET);
  while (fscanf(filePtr, "%31s", buf) == 1) {
    // Skip UTF-8 BOM if present at the very beginning of the file
    const char* wordPtr = buf;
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

utf8char (*getWordListData(FILE* filePtr, int* outCount)) [WORD_LENGTH] {
  *outCount = getWordCount(filePtr);
  if (*outCount == 0)
    return NULL;

  utf8char(*list)[WORD_LENGTH] = calloc((size_t)(*outCount), sizeof(*list));
  if (list == NULL)
    return NULL;

  int count = 0;
  char buf[RAW_BUF_SIZE];

  fseek(filePtr, 0, SEEK_SET);
  while (fscanf(filePtr, "%31s", buf) == 1 && count < *outCount) {
    const char* wordPtr = buf;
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

void compareWords(char* outputComp, const utf8char* inputWord,
                  const utf8char* correctWord) {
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

bool isWord(const utf8char* word, const utf8char (*wordList)[WORD_LENGTH],
            int wordCount) {
  for (int i = 0; i < wordCount; ++i) {
    if (memcmp(word, wordList[i], WORD_LENGTH * sizeof(utf8char)) == 0) {
      return true;
    }
  }
  return false;
}