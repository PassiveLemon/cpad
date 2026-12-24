#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

#include "config.h"

#include <cjson/cJSON.h>

static char default_config[] = "\
{\n\
  \"0\": {\n\
    \"keyType\": 0,\n\
    \"keyAction\": \"114\",\n\
    \"keyRepeat\": true\n\
  },\n\
  \"1\": {\n\
    \"keyType\": 0,\n\
    \"keyAction\": \"115\",\n\
    \"keyRepeat\": true\n\
  }\n\
}\n";

static void createConfig(Cli cli) {
  struct stat buf;   
  if (stat(cli.file, &buf) == 0) return; // File already exists
  printf("[NOTICE] Creating config file...\n");
  FILE *f = fopen(cli.file, "w");
  if (f == NULL) {
    perror("[ERROR] Unable to write config file\n");
    exit(1);
  }
  fputs(default_config, f);
  fclose(f);
}

static Config parseConfig(Cli cli) {
  // Read config file
  FILE *f = fopen(cli.file, "r");
  if (f == NULL) {
    perror("[ERROR] Unable to read config file\n");
    exit(1);
  }
  char buf[8196];
  fread(buf, 1, sizeof(buf), f);
  fclose(f);
  printf("%s", buf);
  // Parse json
  cJSON *json = cJSON_Parse(buf);
  if (json == NULL) {
    printf("[ERROR] Invalid json file\n");
    exit(1);
  }
  // Generate config keys
  Config config;
  for (int i = 0; i < KEYLIMIT; i++) {
    config.keys[i] = (Key){ 0, 0, "" }; // Initialize
  }
  
  cJSON *elem = NULL;
  char *elemKey = NULL;
  cJSON_ArrayForEach(elem, json) {
    elemKey = elem->string;
    char *end;
    int index = strtol(elemKey, &end, 10);
    int type = cJSON_GetObjectItemCaseSensitive(elem, "keyType")->valueint;
    int repeat = cJSON_GetObjectItemCaseSensitive(elem, "keyRepeat")->valueint;
    char *action = cJSON_GetObjectItemCaseSensitive(elem, "keyAction")->valuestring;
    Key key = { type, repeat, strdup(action) }; // Free strdup on cleanup
    if (cli.lvl == 0) printf("[DEBUG] Key %d, type %d, repeat %d, action %s\n", index, type, repeat, action);
    config.keys[index] = key;
  }

  cJSON_Delete(json);
  config.cli = cli;
  return config;
}

Config initConfig(int argc, char *argv[]) {
  Cli cli = parseCli(argc, argv);
  createConfig(cli);
  Config config = parseConfig(cli);
  return config;
}

void cleanupConfig(void) {
  for (int i = 0; i < KEYLIMIT; i++) free(config.keys[i].action);
}

