from heapq import heappop, heappush
from math import inf
from pathlib import Path

words = Path(__file__).parent.joinpath("../inputs/daytwelve.txt").read_text().split()

names, shapes = {}, {}
i = 0
while i < len(words):
    name = words[i + 1][1]
    i += 2
    for rooms in (names, shapes):
        size = len(words[i])
        rooms[name], i = words[i:i + size], i + size

LEFT, RIGHT, UP, DOWN = range(4)
STEP = [(-1, 0), (1, 0), (0, -1), (0, 1)]


def cross_shape(grid):
    size = len(grid)
    mid = size // 2
    doors = [(0, mid), (size - 1, mid), (mid, 0), (mid, size - 1)]
    result = {}
    for a, start in enumerate(doors):
        dist = {start: 0}
        queue = [start]
        for x, y in queue:
            for dx, dy in STEP:
                nx, ny = x + dx, y + dy
                if 0 <= nx < size and 0 <= ny < size and grid[ny][nx] == "." and (nx, ny) not in dist:
                    dist[nx, ny] = dist[x, y] + 1
                    queue.append((nx, ny))
        for b, end in enumerate(doors):
            result[a, b] = dist.get(end, inf)
    return result


def cross_block(grid, inner):
    size = len(grid)
    edge = [
        [(0, j, LEFT) for j in range(size)],
        [(size - 1, j, RIGHT) for j in range(size)],
        [(j, 0, UP) for j in range(size)],
        [(j, size - 1, DOWN) for j in range(size)],
    ]
    result = {}
    for a in range(4):
        dist = {port: 0 for port in edge[a]}
        queue = [(0, port) for port in edge[a]]
        while queue:
            d, (x, y, side) = heappop(queue)
            if d > dist[x, y, side]:
                continue
            room = inner[grid[y][x]]
            near = [((x, y, other), d + room[side, other]) for other in range(4)]
            nx, ny = x + STEP[side][0], y + STEP[side][1]
            if 0 <= nx < size and 0 <= ny < size:
                near.append(((nx, ny, side ^ 1), d + 1))
            for port, cost in near:
                if cost < dist.get(port, inf):
                    dist[port] = cost
                    heappush(queue, (cost, port))
        for b in range(4):
            result[a, b] = min(dist.get(port, inf) for port in edge[b])
    return result


rooms = {name: cross_shape(grid) for name, grid in shapes.items()}
for _ in range(9):
    rooms = {name: cross_block(grid, rooms) for name, grid in names.items()}

print("Part 1:", rooms["T"][LEFT, RIGHT])
