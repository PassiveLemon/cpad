CFLAGS = -D_GNU_SOURCE -Iinc $(shell pkg-config --cflags libevdev libcjson)
LDLIBS = -lcjson -levdev

BUILD = $(CC) $(CFLAGS) -o main src/*.c $(LDLIBS)

install:
	$(BUILD)

bear:
	bear -- $(BUILD)

