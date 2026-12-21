
#include "Pathfinding.h"
#include <math.h>


// Convert world coordinates to grid coordinates
GridCell WorldToGrid(Vector2 position)
{
    int col = (int)floorf(position.x / GRID_CELL_SIZE);
    int row = (int)floorf(position.y / GRID_CELL_SIZE);

    return {row, col};
}


// Convert grid coordinates to world coordinates
Vector2 GridToWorld(GridCell cell)
{
    float x = cell.col * GRID_CELL_SIZE + GRID_CELL_SIZE / 2.0f;
    float y = cell.row * GRID_CELL_SIZE + GRID_CELL_SIZE / 2.0f;

    return {x, y};
}


// Build navigation grid and identify blocked cells
void BuildWalkableGrid(
    Planet planets[],
    int planetCount,
    bool walkable[GRID_ROWS][GRID_COLS])
{
    for (int row = 0; row < GRID_ROWS; row++)
    {
        for (int col = 0; col < GRID_COLS; col++)
        {
            walkable[row][col] = true;

            Vector2 cellCenter = GridToWorld({row, col});

            for (int i = 0; i < planetCount; i++)
            {
                if (planets[i].CheckCollision(
                    cellCenter,
                    GRID_CELL_SIZE / 2.0f))
                {
                    walkable[row][col] = false;
                    break;
                }
            }
        }
    }
}
