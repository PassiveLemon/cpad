CC = gcc
CFLAGS = -Iinc
LDLIBS = -lcjson -levdev

nimpad:
	$(CC) $(CFLAGS) -o $@ src/*.c $(LDLIBS)

