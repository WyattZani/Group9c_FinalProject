/******************************************************************************
 * File        : grid.cpp
 * Owner       : Isaiah (T1, T3, T9)
 * Status      : T1, T3 and T9 DONE (T1 and T3 ported from
 *               Group9FinalDraft1.cpp into the Grid class).
 ******************************************************************************/
#include "grid.h"
#include <iostream>
#include <fstream>
#include <queue>

using namespace std;

// T1 (Isaiah): starts with no size and every cell EMPTY.
Grid::Grid() : side(0) {
    clear();
}

// ------------------------------ T1: size -----------------------------------
// T1 (Isaiah): stores the side length. 0 means "not configured" (used by reset).
void Grid::setSize(int newSide) {
    if (newSide == 0 || (newSide >= MIN_SIDE && newSide <= MAX_SIDE))
        side = newSide;
}
// T1 (Isaiah): returns the side length.
int Grid::getSize() const {
    return side;
}

// T1 (Isaiah): sets every cell back to EMPTY.
void Grid::clear() {
    for (int r = 0; r < MAX_SIDE; r++)
        for (int c = 0; c < MAX_SIDE; c++)
            cells[r][c] = EMPTY;
}

// ---------------------------- Cell access ----------------------------------
// T1 (Isaiah): true when (r, c) is inside the side x side grid.
bool Grid::inBounds(int r, int c) const {
    return r >= 0 && r < side && c >= 0 && c < side;
}

// T1 (Isaiah): true when (r, c) is in bounds and not an obstacle.
bool Grid::isFree(int r, int c) const {
    return inBounds(r, c) && cells[r][c] != OBSTACLE;
}

// T1 (Isaiah): returns the cell at (r, c). Anything outside the grid counts as an obstacle.
Cell Grid::getCell(int r, int c) const {
    if (!inBounds(r, c))
        return OBSTACLE;
    return cells[r][c];
}

// T1 (Isaiah): marks (r, c) as part of the robot's path. Never paints over an obstacle.
void Grid::markVisited(int r, int c) {
    if (isFree(r, c))
        cells[r][c] = VISITED;
}

// T1 (Isaiah): turns every VISITED cell back into EMPTY, keeping the obstacles.
void Grid::clearVisited() {
    for (int r = 0; r < MAX_SIDE; r++)
        for (int c = 0; c < MAX_SIDE; c++)
            if (cells[r][c] == VISITED)
                cells[r][c] = EMPTY;
}

// ------------------------- T3: obstacles -----------------------------------
// T3 (Isaiah): places obstacles Battleship-style (each one is (keep the next line as is)
// T3 (Isaiah): breadth-first search, confirms a route from A to B exists at all.
int Grid::placeObstacles(int count, int size, Point A, Point B, mt19937& rng) {
    clear();
    if (side == 0 || size < 1 || size > side)
        return 0;

    uniform_int_distribution<int> coin(0, 1);
    int placed = 0;

    for (int i = 0; i < count; i++) {
        for (int tries = 0; tries < 200; tries++) {
            bool horizontal = coin(rng) == 1;
            int maxR = horizontal ? side - 1 : side - size;
            int maxC = horizontal ? side - size : side - 1;
            int r0 = uniform_int_distribution<int>(0, maxR)(rng);
            int c0 = uniform_int_distribution<int>(0, maxC)(rng);

            bool ok = true;
            for (int k = 0; k < size && ok; k++) {
                int r = r0 + (horizontal ? 0 : k);
                int c = c0 + (horizontal ? k : 0);
                Point p{r, c};
                if (cells[r][c] != EMPTY || samePoint(p, A) || samePoint(p, B))
                    ok = false;
            }
            if (ok) {
                for (int k = 0; k < size; k++) {
                    int r = r0 + (horizontal ? 0 : k);
                    int c = c0 + (horizontal ? k : 0);
                    cells[r][c] = OBSTACLE;
                }
                placed++;
                break;
            }
        }
    }
    return placed;
}

// Breadth-first search: confirms a route from A to B exists at all.
bool Grid::pathExists(Point A, Point B) const {
    if (!isFree(A.r, A.c) || !isFree(B.r, B.c))
        return false;

    bool seen[MAX_SIDE][MAX_SIDE] = {};
    const int dr[4] = {-1, 1, 0, 0};
    const int dc[4] = {0, 0, -1, 1};
    queue<Point> q;
    q.push(A);
    seen[A.r][A.c] = true;

    while (!q.empty()) {
        Point p = q.front();
        q.pop();
        if (samePoint(p, B))
            return true;
        for (int d = 0; d < 4; d++) {
            int nr = p.r + dr[d];
            int nc = p.c + dc[d];
            if (isFree(nr, nc) && !seen[nr][nc]) {
                seen[nr][nc] = true;
                q.push(Point{nr, nc});
            }
        }
    }
    return false;
}

// ------------------------------ T9: save / load ---------------------------
// File format (plain text, easy to read or edit by hand):
//   ROBOTMAP
//   <side>
//   <A row> <A col>        (0-based)
//   <B row> <B col>
//   <side lines of side characters: '#' obstacle, '.' open>

// T9 (Isaiah): writes the grid size, A, B and every cell to a text file.
// The robot's path is not saved, only the map. Returns false if the file
// cannot be opened.
bool Grid::save(const string& filename, Point A, Point B) const {
    ofstream out(filename);
    if (!out)
        return false;
    out << "ROBOTMAP\n" << side << "\n"
        << A.r << " " << A.c << "\n" << B.r << " " << B.c << "\n";
    for (int r = 0; r < side; r++) {
        for (int c = 0; c < side; c++)
            out << (cells[r][c] == OBSTACLE ? '#' : '.');
        out << "\n";
    }
    return static_cast<bool>(out);
}

// T9 (Isaiah): reads a map saved by save(). The whole file is checked first,
// and the grid only changes if everything is valid: right header, size 3 to 10,
// A and B inside the grid, different and not on an obstacle, every row the right
// length with only '#' or '.', and a route from A to B. Returns false otherwise.
bool Grid::load(const string& filename, Point& A, Point& B) {
    ifstream in(filename);
    if (!in)
        return false;

    string header;
    int newSide = 0;
    Point a, b;
    if (!(in >> header >> newSide >> a.r >> a.c >> b.r >> b.c))
        return false;
    if (header != "ROBOTMAP" || newSide < MIN_SIDE || newSide > MAX_SIDE)
        return false;

    Grid temp;
    temp.setSize(newSide);
    for (int r = 0; r < newSide; r++) {
        string row;
        if (!(in >> row) || (int)row.size() != newSide)
            return false;
        for (int c = 0; c < newSide; c++) {
            if (row[c] == '#')
                temp.cells[r][c] = OBSTACLE;
            else if (row[c] != '.')
                return false;
        }
    }

    if (samePoint(a, b) || !temp.isFree(a.r, a.c) || !temp.isFree(b.r, b.c))
        return false;
    if (!temp.pathExists(a, b))
        return false;

    *this = temp;
    A = a;
    B = b;
    return true;
}
