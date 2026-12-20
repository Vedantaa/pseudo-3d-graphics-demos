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
	$(CC) $(CFLAGS) tests/shading_test.c src/renderer/renderer.c src/sky/sky.c src/sprite/sprite.c src/raycaster/raycaster.c src/map/map.c -o build/shading_test $(LIBS)
	./build/shading_test
	$(CC) $(CFLAGS) -DDrawTexturePro=CaptureStrip tests/sprite_test.c src/sprite/sprite.c src/map/map.c -o build/sprite_test $(LIBS)
	./build/sprite_test
	$(CC) $(CFLAGS) tests/sky_test.c src/sky/sky.c -o build/sky_test -lm
	./build/sky_test
