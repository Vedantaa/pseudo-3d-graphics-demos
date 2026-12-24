Making raycasted visual demos

Now with digital differential analyzer raycasting



![building](readme-images/demo-ex.png)


![buildingncat](readme-images/demo-ex2.png)


Most raylib use code is vibecoded. Write your own effect into artwork and add mathematical functions/physics into operations. Test different function paths and make new effects. Program is written so that one can tune parameters for most effects in src/artworks in the relative c module.

Mathematical functions use rust

## Build and run

On Linux, install GNU Make, GCC, Rust with Cargo, raylib with its headers,
and the OpenGL and X11 development libraries.


make
./build/demo

`make run` builds and launches the demo in one step. To load a specific map,
pass its path to the executable, for example `./build/demo level-maps/terraces.txt`.

## Background music

Put one OGG, MP3, WAV or FLAC recording directly in `assets/music/` with any
filename. The demo loads it on startup and loops it until exit. Leave the
folder empty for silence.

## Moving

WASD to move and shift to run and space to jump.

## Maps

Make plain maps with the create_level.py, add ASCII maps into level-maps. 
