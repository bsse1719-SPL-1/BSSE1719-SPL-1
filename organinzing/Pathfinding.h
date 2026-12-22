
#pragma once

#include "raylib.h"
#include "planet.h"

// Grid configuration
const int GRID_CELL_SIZE = 50;
const int GRID_COLS = 1400 / GRID_CELL_SIZE;
const int GRID_ROWS = 800 / GRID_CELL_SIZE;

const int MAX_PATH_CELLS = GRID_ROWS * GRID_COLS;


// Represents a cell in our navigation grid
struct GridCell
{
    int row;
    int col;
};


// Convert between world and grid coordinates
GridCell WorldToGrid(Vector2 position);

Vector2 GridToWorld(GridCell cell);


// Create grid and identify blocked cells
void BuildWalkableGrid(
    Planet planets[],
    int planetCount,
    bool walkable[GRID_ROWS][GRID_COLS]
);


// Breadth First Search
bool FindPathBFS(
    const bool walkable[GRID_ROWS][GRID_COLS],
    GridCell start,
    GridCell goal,
    GridCell path[],
    int &pathLength
);


// Depth First Search
bool FindPathDFS(
    const bool walkable[GRID_ROWS][GRID_COLS],
    GridCell start,
    GridCell goal,
    GridCell path[],
    int &pathLength
);
