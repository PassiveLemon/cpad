#ifndef INPUT_H
#define INPUT_H

typedef struct KeyPress {
  int index;
  int state;
} KeyPress;

typedef struct Key {
  int type; // Key action: 0 key, 1 shell, 2 macro
  int repeat;
  char *action[1024]; // Key data (Key code, shell script, macro sequence)
} Key;

extern void initDevice(void);
extern void initStream(void);

extern void cleanupDevice(void);
extern void cleanupStream(void);

extern void keyHandler(KeyPress press);
extern void readStream(void);

#endif

