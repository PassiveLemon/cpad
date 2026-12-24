#ifndef CONFIG_H
#define CONFIG_H

#include "main.h"
#include "input.h"

typedef struct Cli {
  char file[2048]; // Config file
  int lvl; // Log level 0-5
  char port[2048]; // Serial port
  int ts; // Logging timestamps
} Cli;

typedef struct Config {
  Cli cli;
  Key keys[KEYLIMIT];
} Config;

extern Config config;

extern Cli parseCli(int argc, char *argv[]);
extern Config initConfig(int argc, char *argv[]);
extern void cleanupConfig(void);

#endif

