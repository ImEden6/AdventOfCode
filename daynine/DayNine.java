import java.io.IOException;
import java.nio.file.Files;
import java.nio.file.Path;
import java.util.List;

public class DayNine {
    private static final int N = 1;
    private static final int S = 2;
    private static final int E = 4;
    private static final int W = 8;

    private static final char[] SHAPES = {'|', '-', 'F', '7', 'L', 'J'};
    private static final int[] SHAPE_MASKS = {N | S, E | W, S | E, S | W, N | E, N | W};
    private static final int[] BASE_TIMES = {2, 3, 5, 7, 11, 13};

    private static int maskOf(char c) {
        return switch (c) {
            case '|' -> N | S;
            case '-' -> E | W;
            case 'F' -> S | E;
            case '7' -> S | W;
            case 'L' -> N | E;
            case 'J' -> N | W;
            default -> 0;
        };
    }

    private static long baseTimeOf(char c) {
        return switch (c) {
            case '|' -> 2;
            case '-' -> 3;
            case 'F' -> 5;
            case '7' -> 7;
            case 'L' -> 11;
            case 'J' -> 13;
            default -> 0;
        };
    }

    public static long solvePart2(List<String> lines) {
        int rows = lines.size();
        int cols = lines.get(0).length();
        char[][] grid = new char[rows][cols];
        for (int r = 0; r < rows; r++) {
            grid[r] = lines.get(r).toCharArray();
        }
        deduceForced(grid, rows, cols);

        int totalTraceCells = 0;
        for (int r = 0; r < rows; r++) {
            for (int c = 0; c < cols; c++) {
                if (grid[r][c] != '#') totalTraceCells++;
            }
        }

        if (!backtrack(grid, rows, cols, totalTraceCells)) {
            throw new IllegalStateException("No solution found");
        }
        return score(grid, rows, cols);
    }

    private static boolean backtrack(char[][] grid, int rows, int cols, int totalTraceCells) {
        int bestR = -1, bestC = -1;
        int bestMust = 0, bestCant = 0;
        int bestCount = 7;

        int[] dr = {-1, 1, 0, 0};
        int[] dc = {0, 0, 1, -1};
        int[] dirBit = {N, S, E, W};
        int[] oppBit = {S, N, W, E};

        for (int r = 0; r < rows; r++) {
            for (int c = 0; c < cols; c++) {
                if (grid[r][c] != '.') continue;
                int must = 0, cant = 0;
                for (int d = 0; d < 4; d++) {
                    int nr = r + dr[d], nc = c + dc[d];
                    if (nr < 0 || nr >= rows || nc < 0 || nc >= cols || grid[nr][nc] == '#') {
                        cant |= dirBit[d];
                    } else if (grid[nr][nc] != '.') {
                        if ((maskOf(grid[nr][nc]) & oppBit[d]) != 0) must |= dirBit[d];
                        else cant |= dirBit[d];
                    }
                }
                int count = 0;
                for (int m : SHAPE_MASKS) {
                    if ((m & must) == must && (m & cant) == 0) count++;
                }
                if (count == 0) return false;
                if (count < bestCount) {
                    bestCount = count;
                    bestR = r;
                    bestC = c;
                    bestMust = must;
                    bestCant = cant;
                    if (count == 1) break;
                }
            }
            if (bestCount == 1) break;
        }

        if (bestR == -1) {
            return isSingleLoop(grid, rows, cols, totalTraceCells);
        }

        for (int i = 0; i < SHAPES.length; i++) {
            int m = SHAPE_MASKS[i];
            if ((m & bestMust) == bestMust && (m & bestCant) == 0) {
                grid[bestR][bestC] = SHAPES[i];
                if (!hasPrematureLoop(grid, rows, cols, bestR, bestC, totalTraceCells)) {
                    if (backtrack(grid, rows, cols, totalTraceCells)) return true;
                }
                grid[bestR][bestC] = '.';
            }
        }
        return false;
    }

    private static boolean hasPrematureLoop(char[][] grid, int rows, int cols, int sr, int sc, int totalTraceCells) {
        int[] dr = {-1, 1, 0, 0};
        int[] dc = {0, 0, 1, -1};
        int[] dirBit = {N, S, E, W};
        int[] oppBit = {S, N, W, E};

        boolean[][] visited = new boolean[rows][cols];
        int[][] queue = new int[rows * cols][2];
        int head = 0, tail = 0;
        queue[tail][0] = sr;
        queue[tail][1] = sc;
        tail++;
        visited[sr][sc] = true;
        boolean allClosed = true;

        while (head < tail) {
            int r = queue[head][0], c = queue[head][1];
            head++;
            int m = maskOf(grid[r][c]);
            for (int d = 0; d < 4; d++) {
                if ((m & dirBit[d]) == 0) continue;
                int nr = r + dr[d], nc = c + dc[d];
                if (nr < 0 || nr >= rows || nc < 0 || nc >= cols || grid[nr][nc] == '#') {
                    return true;
                }
                if (grid[nr][nc] == '.') {
                    allClosed = false;
                } else {
                    if ((maskOf(grid[nr][nc]) & oppBit[d]) == 0) return true;
                    if (!visited[nr][nc]) {
                        visited[nr][nc] = true;
                        queue[tail][0] = nr;
                        queue[tail][1] = nc;
                        tail++;
                    }
                }
            }
        }
        return allClosed && tail < totalTraceCells;
    }

    private static boolean isSingleLoop(char[][] grid, int rows, int cols, int totalTraceCells) {
        for (int r = 0; r < rows; r++) {
            for (int c = 0; c < cols; c++) {
                if (grid[r][c] != '#') {
                    return !hasPrematureLoop(grid, rows, cols, r, c, totalTraceCells);
                }
            }
        }
        return true;
    }

    private static void deduceForced(char[][] grid, int rows, int cols) {

        int[] dr = {-1, 1, 0, 0};
        int[] dc = {0, 0, 1, -1};
        int[] dirBit = {N, S, E, W};
        int[] oppBit = {S, N, W, E};

        boolean changed = true;
        while (changed) {
            changed = false;
            for (int r = 0; r < rows; r++) {
                for (int c = 0; c < cols; c++) {
                    if (grid[r][c] != '.') continue;

                    int must = 0;
                    int cant = 0;

                    for (int d = 0; d < 4; d++) {
                        int nr = r + dr[d];
                        int nc = c + dc[d];
                        if (nr < 0 || nr >= rows || nc < 0 || nc >= cols || grid[nr][nc] == '#') {
                            cant |= dirBit[d];
                        } else if (grid[nr][nc] != '.') {
                            int nMask = maskOf(grid[nr][nc]);
                            if ((nMask & oppBit[d]) != 0) {
                                must |= dirBit[d];
                            } else {
                                cant |= dirBit[d];
                            }
                        }
                    }

                    int validCount = 0;
                    char deduced = '.';
                    for (int i = 0; i < SHAPES.length; i++) {
                        int m = SHAPE_MASKS[i];
                        if ((m & must) == must && (m & cant) == 0) {
                            validCount++;
                            deduced = SHAPES[i];
                        }
                    }

                    if (validCount == 1) {
                        grid[r][c] = deduced;
                        changed = true;
                    }
                }
            }
        }
    }

    public static long solve(List<String> lines) {
        int rows = lines.size();
        int cols = lines.get(0).length();
        char[][] grid = new char[rows][cols];
        for (int r = 0; r < rows; r++) {
            grid[r] = lines.get(r).toCharArray();
        }
        deduceForced(grid, rows, cols);
        return score(grid, rows, cols);
    }

    private static long score(char[][] grid, int rows, int cols) {
        long total = 0;
        for (int r = 0; r < rows; r++) {
            for (int c = 0; c < cols; c++) {
                long bt = baseTimeOf(grid[r][c]);
                if (bt > 0) {
                    long factor = 1L + r + 1000L * c;
                    total += bt * factor;
                }
            }
        }
        return total;
    }

    public static void main(String[] args) throws IOException {
        List<String> input = Files.readAllLines(Path.of("inputs/daynine.txt")).stream()
                .filter(s -> !s.isEmpty())
                .toList();
        System.out.println("part 1: " + solve(input));
        System.out.println("part 2: " + solvePart2(input));
    }
}
