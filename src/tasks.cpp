/******************************************************************************
 * File        : tasks.cpp
 * Owner       : Shared - only edit the functions in YOUR section
 * Status      : Isaiah (T1, T2, T3, T9) and Wyatt (T4, T7, T8) done.
 *               Robert (T5, T6, T10): see his section.
 ******************************************************************************/
#include "tasks.h"
#include <iostream>
#include "display.h"
#include "input.h"

using namespace std;

// =============================== ISAIAH ====================================
// T1 (Isaiah): asks for grid side and obstacle count, then sizes the grid.
// A new grid size makes the old points and obstacles meaningless, so they
// are cleared and have to be set again (options 2 and 3).
void taskConfigureGrid(AppState& state) {
    int side = readInt(" Enter the grid side length", MIN_SIDE, MAX_SIDE);
    int obstacleSize = side / 2;
    cout << "   Each obstacle will be " << obstacleSize << " cell(s) long.\n";
    int count = readInt(" Enter the number of obstacles", 0, side - 1);

    state.grid.clear();
    state.grid.setSize(side);
    state.obstacleCount  = count;
    state.A              = Point{};
    state.B              = Point{};
    state.obstaclesReady = false;
    state.hasRun         = false;

    cout << "\n   Grid set to " << side << " x " << side << " with "
         << count << " obstacle(s). Next, set points A and B (option 2).\n";
}

// T2 (Isaiah): asks for points A and B (must be different).
// New points clear any old obstacles, since an obstacle could now sit on A or B.
void taskSetPoints(AppState& state) {
    int side = state.grid.getSize();
    if (side == 0) {
        cout << "\n   Configure the grid first (option 1).\n";
        return;
    }

    state.A = readPoint("A (start)", side);
    while (true) {
        state.B = readPoint("B (goal)", side);
        if (!samePoint(state.A, state.B))
            break;
        cout << "   Point B must be different from point A.\n";
    }

    state.grid.clear();
    state.obstaclesReady = false;
    state.hasRun         = false;

    cout << "\n   A = (" << state.A.r + 1 << ", " << state.A.c + 1 << "), B = ("
         << state.B.r + 1 << ", " << state.B.c + 1
         << "). Next, generate obstacles (option 3).\n";
}

// T3 (Isaiah): places obstacles, retrying until a route from A to B exists.
// If every attempt fails, it tries again with one fewer obstacle, so a route
// is always guaranteed (0 obstacles always works).
void taskGenerateObstacles(AppState& state) {
    int side = state.grid.getSize();
    if (side == 0) {
        cout << "\n   Configure the grid first (option 1).\n";
        return;
    }
    if (!isSet(state.A) || !isSet(state.B)) {
        cout << "\n   Set points A and B first (option 2).\n";
        return;
    }

    int obstacleSize = side / 2;
    int target = state.obstacleCount;
    bool valid = false;

    while (!valid) {
        for (int attempt = 0; attempt < LAYOUT_ATTEMPTS && !valid; attempt++) {
            int placed = state.grid.placeObstacles(target, obstacleSize,
                                                   state.A, state.B, state.rng);
            valid = (placed == target) && state.grid.pathExists(state.A, state.B);
        }
        if (!valid)
            target--;
    }

    state.obstaclesReady = true;
    state.hasRun         = false;

    if (target < state.obstacleCount)
        cout << "\n   Could not fit all " << state.obstacleCount
             << " obstacles with a route open, so " << target << " were placed.\n";
    else
        cout << "\n   " << target << " obstacle(s) placed, and a route from A to B is open.\n";
    cout << "   Show the grid (option 4) or run the simulation (option 5).\n";
}

// T9 (Isaiah): reads a file name; blank means map.txt. Rejects names with spaces.
static string readFilename() {
    while (true) {
        cout << " File name (Enter for map.txt): ";
        string name;
        if (!getline(cin, name)) exit(1);
        if (name.empty())
            return "map.txt";
        if (name.find(' ') == string::npos)
            return name;
        cout << "   Invalid input - the file name can't contain spaces.\n";
    }
}

// T9 (Isaiah): saves the current map to a file, or loads one, so the same map
// can be used again later.
void taskSaveLoad(AppState& state) {
    cout << "\n   1. Save the current map\n   2. Load a map\n   0. Back\n";
    int choice = readInt(" Choose", 0, 2);

    if (choice == 1) {
        if (!state.obstaclesReady) {
            cout << "\n   Nothing to save yet. Build a map first (options 1, 2 and 3).\n";
            return;
        }
        string name = readFilename();
        if (state.grid.save(name, state.A, state.B))
            cout << "\n   Map saved to " << name << ".\n";
        else
            cout << "\n   Could not save to " << name << ".\n";
    }
    else if (choice == 2) {
        string name = readFilename();
        Point a, b;
        if (!state.grid.load(name, a, b)) {
            cout << "\n   Could not load " << name
                 << ". The file is missing or isn't a valid map, so nothing was changed.\n";
            return;
        }
        state.A = a;
        state.B = b;
        int side = state.grid.getSize();
        int obstacleCells = 0;
        for (int r = 0; r < side; r++)
            for (int c = 0; c < side; c++)
                if (state.grid.getCell(r, c) == OBSTACLE)
                    obstacleCells++;
        state.obstacleCount  = obstacleCells / (side / 2);
        state.obstaclesReady = true;
        state.hasRun         = false;
        cout << "\n   Loaded " << name << ": " << side << " x " << side
             << " grid. Show it (option 4) or run the simulation (option 5).\n";
    }
}

// =============================== WYATT =====================================
// T4: draw the grid with A, B and obstacles.
void taskShowGrid(AppState& state) {
    if (state.grid.getSize() == 0) {
        cout << "\n   Configure the grid first (option 1).\n";
        return;
    }
    if (!isSet(state.A) || !isSet(state.B)) {
        cout << "\n   Set points A and B first (option 2).\n";
        return;
    }
    // the robot hasn't moved yet, so it is drawn at A
    render(state.grid, state.A, state.A, state.B, 0, 0, BATTERY_START, "Map preview");
}


// T7: program description and legend.
void taskHelp(AppState& state) {
    (void)state;
    printHeader();
    printLegend();
    cout << " Typical run: 1 -> 2 -> 3 -> 4 -> 5 -> 6\n";
}

// T8: clear the grid, points and last run.
void taskReset(AppState& state) {
    state.grid.clear();
    state.grid.setSize(0);
    state.obstacleCount  = 0;
    state.A              = Point{};
    state.B              = Point{};
    state.obstaclesReady = false;
    state.hasRun         = false;
    state.lastRun        = RunResult{};
    cout << "\n   Map, points and last run cleared. Run history kept.\n";
}

// =============================== ROBERT ====================================
// T5: build a Navigator and run the animated simulation.
void taskRunSimulation(AppState& state) {
    if (state.grid.getSize() == 0) {
        cout << "\n   Configure the grid first (option 1).\n";
        return;
    }
    if (!isSet(state.A) || !isSet(state.B)) {
        cout << "\n   Set points A and B first (option 2).\n";
        return;
    }
    if (!state.obstaclesReady) {
        cout << "\n   Generate obstacles first (option 3).\n";
        return;
    }

    Navigator nav(state.grid, state.A, state.B, state.rng);
    nav.run();

    state.lastRun = nav.getResult();
    state.hasRun  = true;
    state.history.push_back(state.lastRun);   // saved for T10

    printResults(state.lastRun);
}

// T6: print the result of the last run.
void taskShowResults(AppState& state) {
    if (!state.hasRun) {
        cout << "\n   No run yet. Run the simulation first (option 5).\n";
        return;
    }
    printResults(state.lastRun);
}

// T10 (optional): success rate and averages across all runs.
void taskHistory(AppState& state) {
    if (state.history.empty()) {
        cout << "\n   No runs yet. Run the simulation first (option 5).\n";
        return;
    }

    int runs = state.history.size();
    int reached = 0;
    int totalMoves = 0;
    int totalBattery = 0;

    for (int i = 0; i < runs; i++) {
        if (state.history[i].outcome == REACHED) {
            reached++;
        }
        totalMoves += state.history[i].moves;
        totalBattery += state.history[i].battery;
    }

    cout << "\n   ===== Run history =====\n";
    cout << "   Runs         : " << runs << "\n";
    cout << "   Reached B    : " << reached << " ("
         << 100.0 * reached / runs << "%)\n";
    cout << "   Avg moves    : " << (double)totalMoves / runs << "\n";
    cout << "   Avg battery  : " << (double)totalBattery / runs << "% left\n";
}