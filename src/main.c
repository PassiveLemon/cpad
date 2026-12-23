#include "main.h"
#include "config.h"
#include "input.h"
#include "log.h"

Config config;

int main(int argc, char *argv[]) {
  config = initConfig(argc, argv);
  
}

