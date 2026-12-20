raylib testing visuals

## ASCII levels

From the project root, run `make run` for `level-maps/level_70x70.txt`. To play another level, build once with `make`, then run `./build/game level-maps/lvl1.txt`.

Generate a new level with `python3 create_level.py 40 25 level-maps/room.txt`. Keep rows equally wide, up to 100 columns and 100 rows. Use `#` for walls and `.` for floor. Replace one floor tile with `P` to set the spawn. Without it, the player starts on the first floor tile in reading order. Restart the game to load edits.

## PNG sprites

Replace a floor tile with `C` to place a walk-through cat at eye level. Each gold dot on the map marks one cat. Up to 128 placements share `assets/sprites/cat-eff.png`. Replace that file with an RGBA PNG for transparent cutouts. The image keeps its aspect ratio. Adjust `worldHeight` in `src/sprite/sprite.c` to change its size.
