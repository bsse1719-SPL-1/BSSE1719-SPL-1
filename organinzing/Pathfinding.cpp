#include "Pathfinding.h"
#include <math.h>


GridCell WorldToGrid(Vector2 position)
{
    int col = (int)floorf(position.x / GRID_CELL_SIZE);
    int row = (int)floorf(position.y / GRID_CELL_SIZE);

    return {row, col};
}