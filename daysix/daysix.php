<?php

$graph = [];
foreach (file(__DIR__ . "/../inputs/daysix.txt", FILE_IGNORE_NEW_LINES | FILE_SKIP_EMPTY_LINES) as $line) {
	[$a, $rest] = explode("-", trim($line));
	foreach (explode(",", $rest) as $b) {
		$graph[$a][$b] = true;
		$graph[$b][$a] = true;
	}
}

function bfs($graph, $start)
{
	$visited = [$start => 0];
	$queue = [$start];
	$steps = 0;
	while ($queue) {
		$steps++;
		$newQueue = [];
		foreach ($queue as $node) {
			foreach (array_keys($graph[$node]) as $neighbor) {
				if (!isset($visited[$neighbor])) {
					$visited[$neighbor] = $steps;
					$newQueue[] = $neighbor;
				}
			}
		}
		$queue = $newQueue;
	}
	return $visited;
}

$maxDist = [];
foreach ($graph as $node => $neighbors) {
	$maxDist[$node] = max(bfs($graph, $node));
}

asort($maxDist);
echo "Part 1: " . array_key_first($maxDist) . "\n";

$size = (int) sqrt(count($graph));
$corners = array_keys(array_filter($graph, fn($neighbors) => count($neighbors) == 2));
$distA = bfs($graph, $corners[0]);
$cornerB = null;
foreach ($corners as $corner) {
	if ($distA[$corner] == $size - 1) {
		$cornerB = $corner;
	}
}
$distB = bfs($graph, $cornerB);

$coords = [];
foreach ($graph as $node => $neighbors) {
	$x = intdiv($distA[$node] - $distB[$node] + $size - 1, 2);
	$coords[$node] = [$x, $distA[$node] - $x];
}

function transform($point, $mode)
{
	[$x, $y] = $point;
	if ($mode & 1) {
		[$x, $y] = [$y, $x];
	}
	if ($mode & 2) {
		$x = -$x;
	}
	if ($mode & 4) {
		$y = -$y;
	}
	return [$x, $y];
}

$target = [1 => [47, 30], 2 => [29, 59], 3 => [56, 35]];

for ($mode = 0; $mode < 8; $mode++) {
	[$x1, $y1] = transform($coords[1], $mode);
	$offsetX = $target[1][0] - $x1;
	$offsetY = $target[1][1] - $y1;
	$ok = true;
	foreach ([2, 3] as $node) {
		[$px, $py] = transform($coords[$node], $mode);
		if ($px + $offsetX != $target[$node][0] || $py + $offsetY != $target[$node][1]) {
			$ok = false;
		}
	}
	if ($ok) {
		[$px, $py] = transform($coords[2026], $mode);
		echo "Part 2: " . ($px + $offsetX) . "," . ($py + $offsetY) . "\n";
		break;
	}
}
