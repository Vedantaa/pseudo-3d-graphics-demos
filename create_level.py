"""Generate an empty ASCII level with a one-tile wall around it."""

import argparse
from pathlib import Path


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("width", type=int, help="columns including walls")
    parser.add_argument("height", type=int, help="rows including walls")
    parser.add_argument("output", nargs="?", type=Path,
                        help="output path (default: level-maps/level_WIDTHxHEIGHT.txt)")
    args = parser.parse_args()
    width, height = args.width, args.height
    if min(width, height) < 3:
        parser.error("Both dimensions must be at least 3 to leave an open interior.")

    output = args.output or Path(__file__).parent / "level-maps" / f"level_{width}x{height}.txt"
    border = "#" * width + "\n"
    interior = "#" + "." * (width - 2) + "#\n"
    try:
        output.parent.mkdir(parents=True, exist_ok=True)
        with output.open("x", encoding="ascii") as level:
            level.write(border)
            for _ in range(height - 2):
                level.write(interior)
            level.write(border)
    except FileExistsError:
        parser.error(f"{output} already exists. Choose another output path.")
    except OSError as error:
        parser.error(str(error))
    print(f"Created {output}")


if __name__ == "__main__":
    main()
