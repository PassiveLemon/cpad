#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "config.h"

static void logMessage(char lvl[], char text[]) {
  if (config.cli.ts == 1) {
    time_t cur = time(0);
    printf("[%s]", ctime(&cur));
  }
  printf("[%s] %s\n", lvl, text);
  if (config.cli.lvl == 5) exit(1);
}

void debug(char text[]) {
  logMessage("DEBUG", text);
}

void info(char text[]) {
  logMessage("INFO", text);
}

void notice(char text[]) {
  logMessage("NOTICE", text);
}

void error(char text[]) {
  logMessage("ERROR", text);
}

void fatal(char text[]) {
  logMessage("FATAL", text);
  exit(1);
}

