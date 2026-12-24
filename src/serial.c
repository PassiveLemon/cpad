#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>

#include "config.h"
#include "log.h"
#include "input.h"

#define BAUDRATE B9600

static int stream;

void initStream(void) {
	stream = open(config.cli.port, O_RDWR | O_NOCTTY);
	if (stream < 0) {
		error("Failed to open serial connection");
		return;
	}

	struct termios tty;
  if (tcgetattr(stream, &tty) < 0) {
    error("Failed to get tty");
    close(stream);
    return;
  }
  cfmakeraw(&tty);
  cfsetispeed(&tty, BAUDRATE);
  cfsetospeed(&tty, BAUDRATE);

  tty.c_cflag &= ~CSIZE;
  tty.c_cflag |= CS8 | CLOCAL | CREAD;
  tty.c_cflag &= ~(PARENB | CSTOPB | CRTSCTS);
  tty.c_cc[VMIN] = 1;
  tty.c_cc[VTIME] = 0;

  if (tcsetattr(stream, TCSANOW, &tty) < 0) {
    error("Failed to set tty settings");
    close(stream);
    return;
  }
  info("Connected to pad");
}

void cleanupStream(void) {
  close(stream);
}

void readStream(void) {
  while (1) {
    char buf[2];
    int n = read(stream, buf, sizeof(buf));
    if (n > 0) {
      char *end;
      int num = strtol(buf, &end, 10);
      int index = num / 10;
      KeyPress press = { index, (num - index * 10) };
      keyHandler(press);
    } else {
      error("Failed to read serial stream. Reconnecting...");
      sleep(2);
      break;
    }
  }
}

