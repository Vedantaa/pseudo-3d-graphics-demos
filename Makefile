CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -g
OPS = build/cargo/release/liboperations.a
LIBS = $(OPS) -lraylib -lGL -lm -lpthread -ldl -lrt -lX11

SRC = $(wildcard src/*.c src/*/*.c src/sources/*/*.c)
TARGET = build/demo

.PHONY: all run clean test operations
all: operations
	mkdir -p build
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET) $(LIBS)

run: all
	./$(TARGET)

clean:
	rm -rf build

MAP = src/sources/map/map.c
PLAYER = src/player/player.c src/sources/mov-params/mov-params.c $(MAP)
COMPOSITION = src/composition/composition.c src/sources/visual-params/visual-params.c

test: operations
	mkdir -p build
	$(CC) $(CFLAGS) tests/player_test.c $(PLAYER) -o build/player_test $(LIBS)
	./build/player_test
	$(CC) $(CFLAGS) tests/frame_test.c src/frame.c $(PLAYER) $(COMPOSITION) -o build/frame_test $(LIBS)
	./build/frame_test
	$(CC) $(CFLAGS) tests/jump_test.c $(PLAYER) -o build/jump_test $(LIBS)
	./build/jump_test
	$(CC) $(CFLAGS) tests/shading_test.c $(COMPOSITION) -o build/shading_test $(LIBS)
	./build/shading_test
	$(CC) $(CFLAGS) tests/sprite_test.c $(MAP) -o build/sprite_test $(LIBS)
	./build/sprite_test
	$(CC) $(CFLAGS) tests/sky_test.c $(COMPOSITION) -o build/sky_test $(LIBS)
	./build/sky_test
	$(CC) $(CFLAGS) tests/projection_test.c $(MAP) -o build/projection_test $(LIBS)
	./build/projection_test
	$(CC) $(CFLAGS) tests/terrain_test.c $(PLAYER) -o build/terrain_test $(LIBS)
	./build/terrain_test

operations:
	cargo build --release --manifest-path src/operations/Cargo.toml --target-dir build/cargo
