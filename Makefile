CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -g
LIBS = -lraylib -lGL -lm -lpthread -ldl -lrt -lX11

SRC = $(wildcard src/*.c src/*/*.c)
TARGET = build/game

all:
	mkdir -p build
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET) $(LIBS)

run: all
	./$(TARGET)

clean:
	rm -rf build
