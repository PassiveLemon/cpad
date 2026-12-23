#include "config.h"
#include "input.h"

Config config;

int main(int argc, char *argv[]) {
  config = initConfig(argc, argv);

  initDevice();
  initStream();

  readStream();

  cleanupDevice();
  cleanupStream();
  return 0;
}

