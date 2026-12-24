#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "config.h"

static void logMessage(char lvl[], int i, char text[]) {
  char timestamp[80];
  if (config.cli.ts == 1) {
    time_t cur = time(0);
    struct tm *timeinfo = localtime(&cur);
    strftime(timestamp, 80,"[%F-%I:%M%S]", timeinfo);
  }
  printf("%s[%s] %s\n", timestamp, lvl, text);
  if (i == 4) exit(1);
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

