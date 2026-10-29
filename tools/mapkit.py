"""Carves the written levels' maps in code (the maps of tools/maps/*.py): rooms, corridors, doors, things and
triggers on a grid of 2 m cells, checked as they are put (a thing on a wall is an error), and the level file written
with its head, its keys, the map and the sections ([npcs], [talk], [lines], [hints]) after it.

    from mapkit import Grid
    g = Grid(30, 40)
    g.room(2, 2, 10, 14)            # floor from row 2, column 2 to row 10, column 14 (inclusive)
    g.put(6, 15, "/")               # a door
    g.mark({(4, 4): "P"})           # things on floor cells
    g.trigger("a", [(5, 5), (5, 6)])
    g.write("assets/levels/x.txt", head, keys, sections)
"""
import os
import sys


class Grid:
    """The map: rows of characters, '#' everywhere at first."""

    def __init__(self, rows, cols):
        self.g = [["#"] * cols for _ in range(rows)]
        self.rows, self.cols = rows, cols

    def room(self, r0, c0, r1, c1, ch="."):
        """Fills a rectangle (inclusive) with a cell kind (floor by default)."""
        for r in range(r0, r1 + 1):
            for c in range(c0, c1 + 1):
                self.g[r][c] = ch

    def hline(self, r, c0, c1, ch="."):
        self.room(r, min(c0, c1), r, max(c0, c1), ch)

    def vline(self, c, r0, r1, ch="."):
        self.room(min(r0, r1), c, max(r0, r1), c, ch)

    def put(self, r, c, ch):
        self.g[r][c] = ch

    def at(self, r, c):
        return self.g[r][c]

    def mark(self, marks, on="._=123456789"):
        """Things on floor cells: {(r, c): char}; anything on a wall (or another thing) stops the script."""
        for (r, c), ch in marks.items():
            if self.g[r][c] not in on:
                sys.exit(f"{r},{c} is {self.g[r][c]!r}, wanted {ch}")
            self.g[r][c] = ch

    def trigger(self, letter, cells):
        """A trigger's cells (a line is spoken when the hero first steps on one)."""
        for r, c in cells:
            if self.g[r][c] != ".":
                sys.exit(f"trigger {letter} at {r},{c} is {self.g[r][c]!r}")
            self.g[r][c] = letter

    def text(self):
        return "\n".join("".join(row) for row in self.g)

    def write(self, path, head, keys, sections):
        """The level file: the comment head, the keys (a list of lines), [map], then each section (name, lines)."""
        out = [head.rstrip("\n"), "", *keys, "", "[map]", self.text(), ""]
        for name, lines in sections:
            out += [f"[{name}]", *lines, ""]
        os.makedirs(os.path.dirname(path), exist_ok=True)
        with open(path, "w", encoding="utf-8", newline="\n") as f:
            f.write("\n".join(out))
        print("written", path)
