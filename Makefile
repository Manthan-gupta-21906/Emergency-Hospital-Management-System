CC = gcc

CFLAGS = -Wall -Wextra -Iinclude \
         $(shell pkg-config --cflags gtk4)

LIBS = $(shell pkg-config --libs gtk4)

TARGET = build/ehms

SOURCES = $(shell find src -name '*.c')

all: $(TARGET)

$(TARGET): $(SOURCES)
	mkdir -p build
	$(CC) $(SOURCES) $(CFLAGS) -o $(TARGET) $(LIBS)

run: all
	./$(TARGET)

clean:
	rm -rf build/*

.PHONY: all run clean