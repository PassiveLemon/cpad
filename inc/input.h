#ifndef INPUT_H
#define INPUT_H

#include "main.h"

typedef struct Key {
  int type; // Key action: 0 key, 1 shell, 2 macro
  int repeat;
  char action[1024]; // Key data (Key code, shell script, macro sequence)
} Key;

#endif

