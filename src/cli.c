#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <argp.h>

#include "config.h"

const char *argp_program_version = "xxx";

static struct argp_option options[] = {
  {"timestamp", 't', 0, 0, "Print timestamps when logging" },
  {"file", 'f', "FILE", 0, "Location of the configuration file" },
  {"lvl", 'l', "LVL", 0, "Logging level. One of debug, info (default), notice, warn, error, fatal, none" },
  {"port", 'p', "PORT", 0, "The serial port to use" },
  { 0 }
};

static error_t parseOpt(int key, char *arg, struct argp_state *state) {
  Cli *cli = state->input;
  switch (key) {
    case 't':
      cli->ts = 1;
      break;
    case 'f':
      strcpy(cli->file, arg);
      break;
    case 'l': {
      char *end;
      int num = strtol(arg, &end, 10);
      if (arg == end) {
        printf("[ERROR] LVL is not valid\n");
      } else cli->lvl = num;
      break;
    }
    case 'p':
      strcpy(cli->port, arg);
      break;
  }
  return 0;
}

static struct argp argp = { options, parseOpt };

Cli parseCli(int argc, char *argv[]) {
  Cli cli = { "~/.config/nimpad/config.json", 1, "/dev/ttyACM0",  0 };
  argp_parse(&argp, argc, argv, 0, 0, &cli);
  if (cli.lvl == 0) {
    printf("[DEBUG] FILE: %s\n", cli.file);
    printf("[DEBUG] LVL: %d\n", cli.lvl);
    printf("[DEBUG] PORT: %s\n", cli.port);
    printf("[DEBUG] TS: %d\n", cli.ts);
  }
  return cli;
}

