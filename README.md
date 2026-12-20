raylib testing visuals

## ASCII levels

From the project root, run `make run` for `level-maps/lvl1.txt`. To play another level, build once with `make`, then run `./build/game level-maps/level_70x70.txt`.

Generate a new level with `python3 create_level.py 40 25 level-maps/room.txt`. Keep rows equally wide, up to 100 columns and 100 rows. Use `#` for walls and `.` for floor. Replace one floor tile with `P` to set the spawn. Without it, the player starts on the first floor tile in reading order. Restart the game to load edits.
