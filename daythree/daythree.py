from pathlib import Path

grid = Path(__file__).parent.joinpath("../inputs/daythree.txt").read_text().split()
h, w = len(grid), len(grid[0])

part1 = 0
for y in range(h):
    for x in range(w):
        for s in range(1, min(h - y, w - x)):
            if grid[y][x] == grid[y][x + s] == grid[y + s][x] == grid[y + s][x + s] == "#":
                part1 += 1

print("Part 1:", part1)

trees = {(x, y) for y, row in enumerate(grid) for x, c in enumerate(row) if c == "#"}

part2 = 0
for ax, ay in trees:
    for bx, by in trees:
        dx, dy = bx - ax, by - ay
        if (dx or dy) and (bx - dy, by + dx) in trees and (ax - dy, ay + dx) in trees:
            part2 += 1

print("Part 2:", part2 // 4)