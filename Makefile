CFLAGS = -D_GNU_SOURCE -Iinc $(shell pkg-config --cflags libevdev libcjson)
LDLIBS = -lcjson -levdev

BUILD = $(CC) $(CFLAGS) -o out/cpad src/*.c $(LDLIBS)

install:
	mkdir -p out
	$(BUILD)

bear:
	mkdir -p out
	bear -- $(BUILD)

