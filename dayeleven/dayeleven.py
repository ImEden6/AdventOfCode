from math import inf
from pathlib import Path

data = Path(__file__).parent.joinpath("../inputs/dayeleven.txt").read_text().splitlines()
instructions = [line.split() for line in data]


def get_range(words):
    if len(words) < 6:
        return -inf, inf
    num = int(words[8])
    return (-inf, num - 1) if words[7] == "<" else (num + 1, inf)


result = 2026
for words in instructions:
    low, high = get_range(words)
    if low <= result <= high:
        result = result + int(words[4]) if words[3] == "+" else int(words[2]) - result

print("Part 1:", result)

my_list = [(2026, 2026)]
for words in reversed(instructions):
    low, high = get_range(words)
    temp_list = []
    for start, end in my_list:
        if words[3] == "+":
            new_start, new_end = start - int(words[4]), end - int(words[4])
        else:
            new_start, new_end = int(words[2]) - end, int(words[2]) - start
        temp_list.append((max(new_start, low), min(new_end, high)))
        temp_list.append((start, min(end, low - 1)))
        temp_list.append((max(start, high + 1), end))
    my_list = []
    for start, end in sorted(pair for pair in temp_list if pair[0] <= pair[1]):
        if my_list and start <= my_list[-1][1] + 1:
            my_list[-1] = (my_list[-1][0], max(end, my_list[-1][1]))
        else:
            my_list.append((start, end))

total = sum(end - start + 1 for start, end in my_list)
print("Part 2:", total)
