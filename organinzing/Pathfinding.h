
#pragma once

#include "raylib.h"
#include "planet.h"

// Grid configuration
const int GRID_CELL_SIZE = 50;
const int GRID_COLS = 28;
const int GRID_ROWS = 16;
const int MAX_PATH_CELLS = GRID_ROWS * GRID_COLS;

// Represents a cell in the grid
struct GridCell
{
    int row;
    int col;
};

// Build grid and mark planets as obstacles
void BuildWalkableGrid(
    Planet planets[],
    int planetCount,
    bool walkable[GRID_ROWS][GRID_COLS]
);

// Convert between world coordinates and grid coordinates
GridCell WorldToGrid(Vector2 position);
Vector2 GridToWorld(GridCell cell);

// Pathfinding algorithms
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
