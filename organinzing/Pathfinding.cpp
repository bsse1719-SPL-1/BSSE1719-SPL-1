
#include "Pathfinding.h"
#include <algorithm>

// Check whether a grid cell is inside the grid
bool IsInsideGrid(int row, int col)
{
    return row >= 0 && row < GRID_ROWS &&
           col >= 0 && col < GRID_COLS;
}

// Convert world position into grid coordinates
GridCell WorldToGrid(Vector2 position)
{
    int col = (int)(position.x / GRID_CELL_SIZE);
    int row = (int)(position.y / GRID_CELL_SIZE);

    return {row, col};
}

// Convert grid coordinates into world position
Vector2 GridToWorld(GridCell cell)
{
    return {
        cell.col * GRID_CELL_SIZE + GRID_CELL_SIZE / 2.0f,
        cell.row * GRID_CELL_SIZE + GRID_CELL_SIZE / 2.0f
    };
}

// Create grid and mark planet locations as blocked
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

            // Check whether this cell overlaps a planet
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


// Reconstruct path using parent information
bool ReconstructPath(
    int parent[GRID_ROWS][GRID_COLS],
    int startIndex,
    int goalIndex,
    GridCell path[],
    int &pathLength)
{
    int reversePath[MAX_PATH_CELLS];
    int count = 0;

    int current = goalIndex;

    while (current != -1 && count < MAX_PATH_CELLS)
    {
        reversePath[count++] = current;

        if (current == startIndex)
            break;

        current = parent[current / GRID_COLS][current % GRID_COLS];
    }

    if (count == 0 || reversePath[count - 1] != startIndex)
        return false;

    pathLength = 0;

    // Reverse the path so it goes from start to goal
    for (int i = count - 1; i >= 0; i--)
    {
        int index = reversePath[i];

        path[pathLength++] = {
            index / GRID_COLS,
            index % GRID_COLS
        };
    }

    return true;
}


// ===============================
// BREADTH FIRST SEARCH
// ===============================

bool FindPathBFS(
    const bool walkable[GRID_ROWS][GRID_COLS],
    GridCell start,
    GridCell goal,
    GridCell path[],
    int &pathLength)
{
    pathLength = 0;

    if (!IsInsideGrid(start.row, start.col) ||
        !IsInsideGrid(goal.row, goal.col))
        return false;

    if (!walkable[start.row][start.col] ||
        !walkable[goal.row][goal.col])
        return false;

    bool visited[GRID_ROWS][GRID_COLS] = {};
    int parent[GRID_ROWS][GRID_COLS];

    for (int r = 0; r < GRID_ROWS; r++)
    {
        for (int c = 0; c < GRID_COLS; c++)
        {
            parent[r][c] = -1;
        }
    }

    // Manual queue for BFS
    int queue[MAX_PATH_CELLS];

    int front = 0;
    int rear = 0;

    int startIndex = start.row * GRID_COLS + start.col;
    int goalIndex = goal.row * GRID_COLS + goal.col;

    queue[rear++] = startIndex;
    visited[start.row][start.col] = true;

    // Four directions: up, right, down, left
    int rowMove[] = {-1, 0, 1, 0};
    int colMove[] = {0, 1, 0, -1};

    while (front < rear)
    {
        int current = queue[front++];

        int row = current / GRID_COLS;
        int col = current % GRID_COLS;

        if (current == goalIndex)
        {
            return ReconstructPath(
                parent, startIndex, goalIndex,
                path, pathLength
            );
        }

        for (int i = 0; i < 4; i++)
        {
            int newRow = row + rowMove[i];
            int newCol = col + colMove[i];

            if (IsInsideGrid(newRow, newCol) &&
                walkable[newRow][newCol] &&
                !visited[newRow][newCol])
            {
                visited[newRow][newCol] = true;

                int nextIndex = newRow * GRID_COLS + newCol;

                parent[newRow][newCol] = current;

                queue[rear++] = nextIndex;
            }
        }
    }

    return false;
}


// ===============================
// DEPTH FIRST SEARCH
// ===============================

bool FindPathDFS(
    const bool walkable[GRID_ROWS][GRID_COLS],
    GridCell start,
    GridCell goal,
    GridCell path[],
    int &pathLength)
{
    pathLength = 0;

    if (!IsInsideGrid(start.row, start.col) ||
        !IsInsideGrid(goal.row, goal.col))
        return false;

    if (!walkable[start.row][start.col] ||
        !walkable[goal.row][goal.col])
        return false;

    bool visited[GRID_ROWS][GRID_COLS] = {};
    int parent[GRID_ROWS][GRID_COLS];

    for (int r = 0; r < GRID_ROWS; r++)
    {
        for (int c = 0; c < GRID_COLS; c++)
        {
            parent[r][c] = -1;
        }
    }

    // Manual stack for DFS
    int stack[MAX_PATH_CELLS];
    int top = -1;

    int startIndex = start.row * GRID_COLS + start.col;
    int goalIndex = goal.row * GRID_COLS + goal.col;

    stack[++top] = startIndex;
    visited[start.row][start.col] = true;

    int rowMove[] = {-1, 0, 1, 0};
    int colMove[] = {0, 1, 0, -1};

    while (top >= 0)
    {
        int current = stack[top--];

        int row = current / GRID_COLS;
        int col = current % GRID_COLS;

        if (current == goalIndex)
        {
            return ReconstructPath(
                parent, startIndex, goalIndex,
                path, pathLength
            );
        }

        for (int i = 0; i < 4; i++)
        {
            int newRow = row + rowMove[i];
            int newCol = col + colMove[i];

            if (IsInsideGrid(newRow, newCol) &&
                walkable[newRow][newCol] &&
                !visited[newRow][newCol])
            {
                visited[newRow][newCol] = true;

                int nextIndex = newRow * GRID_COLS + newCol;

                parent[newRow][newCol] = current;

                stack[++top] = nextIndex;
            }
        }
    }

    return false;
}
