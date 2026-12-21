
#pragma once

#include "raylib.h"
#include "planet.h"

// Grid configuration
const int GRID_CELL_SIZE = 50;

const int GRID_COLS = 1400 / GRID_CELL_SIZE;
const int GRID_ROWS = 800 / GRID_CELL_SIZE;

const int MAX_PATH_CELLS = GRID_ROWS * GRID_COLS;


struct GridCell
{
    int row;
    int col;
};


void BuildWalkableGrid(
    Planet planets[],
    int planetCount,
    bool walkable[GRID_ROWS][GRID_COLS]
);



bool FindPathBFS(
    const bool walkable[GRID_ROWS][GRID_COLS],
    GridCell start,
    GridCell goal,
    GridCell path[],
    int &pathLength
);

bool FindPathDFS(
    const bool walkable[GRID_ROWS][GRID_COLS],
    GridCell start,
    GridCell goal,
    GridCell path[],
    int &pathLength
);