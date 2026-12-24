#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "config.h"
#include "log.h"
#include "input.h"

#include <libevdev/libevdev.h>
#include <libevdev/libevdev-uinput.h>

static struct libevdev *evdev;
static struct libevdev_uinput *uinput;

void initDevice(void) {
  evdev = libevdev_new();
  libevdev_set_name(evdev, "Nimpad Input");
  int ret = libevdev_enable_event_type(evdev, EV_KEY);
  if (ret != 0) {
    error("Failed to set EV_KEY");
    libevdev_free(evdev);
    return;
  };
  for (int i = 0; i <= 248; i++) {
    ret = libevdev_enable_event_code(evdev, EV_KEY, i, 0);
    if (ret != 0) {
      error("Failed to set event codes");
      libevdev_free(evdev);
      return;
    }
  }
  ret = libevdev_uinput_create_from_device(evdev, LIBEVDEV_UINPUT_OPEN_MANAGED, &uinput);
  if (ret != 0) {
    error("Failed to create uinput device");
    libevdev_free(evdev);
    libevdev_uinput_destroy(uinput);
    return;
  };
  info("Input device created");
}

void cleanupDevice(void) {
  libevdev_uinput_destroy(uinput);
}

static void sendKey(int key, int state) {
  libevdev_uinput_write_event(uinput, EV_KEY, key, state);
  libevdev_uinput_write_event(uinput, EV_SYN, SYN_REPORT, 0);
}

static void manageKey(char *action[], int state, int repeat) {
  char *copy = strdup(*action); // Copy as to not modify the config
  char *end;
  int code = strtol(copy, &end, 10);
  if (*action == end) {
    warn("Key Action specified, but no integer was provided");
  } else {
    if (repeat == 1) sendKey(code, state);
    else if (state == 1) {
      sendKey(code, 1);
      sendKey(code, 0);
    }
  }
  free(copy);
}

static void runShellCmd(char *action[], int state) {
  if (state != 1) return;
  int pid = fork();
  if (pid < 0) {
    error("Failed to fork");
    exit(1);
  };
  if (pid > 0) return; // Parent
  char *args[] = { "/bin/sh", "-c", *action, NULL };
  execvp(args[0], args);
  error("Failed to exec shell cmd");
}

static void runKeySequence(char *action[], int state) {
  if (state != 1) return;
  char *copy = strdup(*action); // Copy as to not modify the config
  char* token = strtok(copy, " ");
  while (token) {
    char *end;
    int code = strtol(token, &end, 10);
    // Ignore all but the last null term
    if ((copy == end) || *end != '\0') {
      warn("Key Macro specified, but a non int value was provided");
    } else {
      sendKey(code, 1);
      sendKey(code, 0);
    }
    token = strtok(NULL, " ");
  }
  free(copy);
}

void keyHandler(KeyPress press) {
  Key key = config.keys[press.index];
  if (config.cli.lvl == 0) printf("[DEBUG] Key %d, state %d, type %d, repeat %d, action %s\n", press.index, press.state, key.type, key.repeat, *key.action);
  if (strcmp(*key.action, "") == 0) return;
  switch (key.type) {
    case 0:
      manageKey(key.action, press.state, key.repeat);
      break;
    case 1:
      runShellCmd(key.action, press.state);
      break;
    case 2:
      runKeySequence(key.action, press.state);
      break;
  }
}

