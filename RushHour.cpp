// Frees all dynamically allocated board and entity arrays.
void freeGame() {
    if (grid) {
        for (int r = 0; r < BOARD; r++) delete[] grid[r];
        delete[] grid;
        grid = 0;
    }
    delete[] carR; delete[] carC; delete[] carDir; delete[] carCol; delete[] carFlag;
    delete[] obsR; delete[] obsC; delete[] obsType;
    delete[] pasR; delete[] pasC; delete[] pasDR; delete[] pasDC;
    carR = carC = carDir = carCol = carFlag = 0;
    obsR = obsC = obsType = 0;
    pasR = pasC = pasDR = pasDC = 0;
    carCount = obsCount = pasCount = 0;
}
// Counts reachable road cells from the taxi using BFS.
int countReachable() {
    int total = BOARD * BOARD, *seen = new int[total], *queue = new int[total];
    for (int i = 0; i < total; i++) seen[i] = 0;
    int head = 0, tail = 0, reached = 0, start = taxiR * BOARD + taxiC;
    seen[start] = 1;
    queue[tail++] = start;
    while (head < tail) {
        int cur = queue[head++];
        reached++;
        int r = cur / BOARD, c = cur % BOARD;
        for (int d = 0; d < 4; d++) {
            int nr = r + dR[d], nc = c + dC[d];
            if (isRoad(nr, nc) && obsAt(nr, nc) < 0 && pasAt(nr, nc) < 0 && !seen[nr * BOARD + nc]) {
                seen[nr * BOARD + nc] = 1;
                queue[tail++] = nr * BOARD + nc;
            }
        }
    }
    delete[] seen;
    delete[] queue;
    return reached;
}
// Counts total road cells on the grid.
int countRoads() {
    int n = 0;
    for (int r = 0; r < BOARD; r++) {
        for (int c = 0; c < BOARD; c++) {
            if (grid[r][c] == 0) n++;
        }
    }
    return n;
}
// Protects corners and the taxi's starting area from becoming buildings.
int isProtected(int r, int c) {
    if ((r == 0 || r == BOARD - 1) && (c == 0 || c == BOARD - 1)) return 1;
    if (r <= 1 && c <= 1) return 1;
    return 0;
}
// Generates a connected 20x20 city grid with ~35% building cells.
void generateBoard() {
    grid = new int*[BOARD];
    for (int r = 0; r < BOARD; r++) {
        grid[r] = new int[BOARD];
        for (int c = 0; c < BOARD; c++) grid[r][c] = 0;
    }
    obsCount = 0;
    int target = BOARD * BOARD * 35 / 100, built = 0, attempts = 0;
    while (built < target && attempts < 8000) {
        attempts++;
        int strict = (attempts < 3500), len = 2 + rnd(4);
        if (built + len > target) len = target - built;
        int horizontal = rnd(2), r0 = rnd(BOARD), c0 = rnd(BOARD), br[5], bc[5], ok = 1;
        for (int k = 0; k < len && ok; k++) {
            br[k] = r0 + (horizontal ? 0 : k);
            bc[k] = c0 + (horizontal ? k : 0);
            if (!inside(br[k], bc[k]) || grid[br[k]][bc[k]] == 1 || isProtected(br[k], bc[k])) {
                ok = 0;
                break;
            }
            if (strict) {
                for (int dr = -1; dr <= 1 && ok; dr++) {
                    for (int dc = -1; dc <= 1; dc++) {
                        if (inside(br[k] + dr, bc[k] + dc) && grid[br[k] + dr][bc[k] + dc] == 1) {
                            ok = 0;
                            break;
                        }
                    }
                }
            }
        }
        if (!ok) continue;
        for (int k = 0; k < len; k++) grid[br[k]][bc[k]] = 1;
        if (countReachable() == countRoads()) built += len;
        else for (int k = 0; k < len; k++) grid[br[k]][bc[k]] = 0;
    }
}
// Places alternating trees and boxes without disconnecting roads.
void placeObstacles() {
    obsCount = 0;
    int tries = 0;
    while (obsCount < NUMOBS && tries < 3000) {
        tries++;
        int r = rnd(BOARD), c = rnd(BOARD);
        if (!cellFree(r, c) || manhattan(r, c, taxiR, taxiC) < 3) continue;
        obsR[obsCount] = r;
        obsC[obsCount] = c;
        obsType[obsCount] = obsCount % 2;
        obsCount++;
        if (countReachable() != countRoads() - obsCount - pasCount) obsCount--;
    }
}
// Spawns one AI traffic car away from the taxi.
int addCar() {
    if (carCount >= MAXCARS) return 0;
    for (int tries = 0; tries < 1000; tries++) {
        int r = rnd(BOARD), c = rnd(BOARD);
        if (!cellFree(r, c) || manhattan(r, c, taxiR, taxiC) < 5) continue;
        carR[carCount] = r;
        carC[carCount] = c;
        carDir[carCount] = rnd(4);
        carCol[carCount] = CAR_PALETTE[rnd(6)];
        carFlag[carCount] = 0;
        carCount++;
        return 1;
    }
    return 0;
}
