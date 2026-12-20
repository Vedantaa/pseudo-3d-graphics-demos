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

.PHONY: test
test:
	mkdir -p build
	$(CC) $(CFLAGS) tests/player_test.c src/player/player.c src/map/map.c -o build/player_test $(LIBS)
	./build/player_test
	$(CC) $(CFLAGS) tests/shading_test.c src/renderer/renderer.c src/raycaster/raycaster.c src/map/map.c -o build/shading_test $(LIBS)
	./build/shading_test
