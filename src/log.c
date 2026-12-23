#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "config.h"

static void logMessage(char lvl[], int i, char text[]) {
  if (config.cli.ts == 1) {
    time_t cur = time(0);
    printf("[%s]", ctime(&cur));
  }
  printf("[%s] %s\n", lvl, text);
  if (i == 5) exit(1);
  if (i > 2) perror("");
}

void debug(char text[]) {
  logMessage("DEBUG", 0, text);
}

void info(char text[]) {
  logMessage("INFO", 1, text);
}

void notice(char text[]) {
  logMessage("NOTICE", 2, text);
}

void error(char text[]) {
  logMessage("ERROR", 3, text);
}

void fatal(char text[]) {
  logMessage("FATAL", 4, text);
}

