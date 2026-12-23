#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <argp.h>

#include "config.h"

#include <cjson/cJSON.h>

static void createConfig(void) { }

static Config parseConfig(Cli cli) {
  char buf[8196];
  FILE *f = fopen(cli.file, "r");
  if (f == NULL) {
    printf("[ERROR] Unable to open the file\n");
    exit(1);
  }
  fread(buf, 1, sizeof(buf), f);
  fclose(f);

  cJSON *json = cJSON_Parse(buf);
  if (json == NULL) {
    printf("[ERROR] Invalid json file\n");
    const char *error_ptr = cJSON_GetErrorPtr();
    if (error_ptr != NULL) {
      printf("[ERROR] %s\n", error_ptr);
    }
    cJSON_Delete(json);
    exit(1);
  }
  // Generate config keys
  Config config;
  cJSON *elem = NULL;
  char *elemKey = NULL;
  cJSON_ArrayForEach(elem, json) {
    elemKey = elem->string;
    char *end;
    int index = strtol(elemKey, &end, 10);
    int type = cJSON_GetObjectItemCaseSensitive(elem, "keyType")->valueint;
    int repeat = cJSON_GetObjectItemCaseSensitive(elem, "keyRepeat")->valueint;
    char *action = cJSON_GetObjectItemCaseSensitive(elem, "keyAction")->valuestring;
    Key key = { type, repeat, strdup(action) };
    if (cli.lvl == 0) printf("[DEBUG] Key %d, type %d, repeat %d, action %s\n", index, type, repeat, action);
    config.keys[index] = key;
  }
  cJSON_Delete(json);
  config.cli = cli;
  return config;
}

Config initConfig(int argc, char *argv[]) {
  Cli cli = parseCli(argc, argv);
  Config config = parseConfig(cli);
  return config;
}

