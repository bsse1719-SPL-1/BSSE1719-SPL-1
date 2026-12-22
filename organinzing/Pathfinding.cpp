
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





// Reconstruct the path using the parent array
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

    // Trace backwards from goal to start
    while (current != -1 && count < MAX_PATH_CELLS)
    {
        reversePath[count++] = current;

        if (current == startIndex)
        {
            break;
        }

        int row = current / GRID_COLS;
        int col = current % GRID_COLS;

        current = parent[row][col];
    }

    // Make sure we actually reached the start
    if (count == 0 || reversePath[count - 1] != startIndex)
    {
        return false;
    }

    // Reverse the path
    pathLength = 0;

    for (int i = count - 1; i >= 0; i--)
    {
        int index = reversePath[i];

        int row = index / GRID_COLS;
        int col = index % GRID_COLS;

        path[pathLength++] = {row, col};
    }

    return true;
}


// Check whether a cell is inside the grid/map
bool IsInsideGrid(int row, int col)
{
    return row >= 0 && row < GRID_ROWS &&
           col >= 0 && col < GRID_COLS;
}





bool FindPathBFS(
    const bool walkable[GRID_ROWS][GRID_COLS],
    GridCell start,
    GridCell goal,
    GridCell path[],
    int &pathLength)
{
    pathLength = 0;

    // Check whether start and goal are inside the grid
    if (!IsInsideGrid(start.row, start.col) ||
        !IsInsideGrid(goal.row, goal.col))
    {
        return false;
    }

    // Check whether start and goal are walkable
    if (!walkable[start.row][start.col] ||
        !walkable[goal.row][goal.col])
    {
        return false;
    }

    // Track visited cells
    bool visited[GRID_ROWS][GRID_COLS] = {};

    // Store the parent of each cell
    int parent[GRID_ROWS][GRID_COLS];

    // Initialize parent array
    for (int r = 0; r < GRID_ROWS; r++)
    {
        for (int c = 0; c < GRID_COLS; c++)
        {
            parent[r][c] = -1;
        }
    }

    // Create a manual queue
    int queue[MAX_PATH_CELLS];

    int front = 0;
    int rear = 0;

    // Convert start and goal into single integer indices
    int startIndex = start.row * GRID_COLS + start.col;
    int goalIndex = goal.row * GRID_COLS + goal.col;

    // Insert starting cell into queue
    queue[rear++] = startIndex;

    visited[start.row][start.col] = true;

    // Four possible movement directions
    int rowMove[] = {-1, 0, 1, 0};
    int colMove[] = {0, 1, 0, -1};

    // BFS traversal
    while (front < rear)
    {
        // Remove the first element from queue
        int current = queue[front++];

        int row = current / GRID_COLS;
        int col = current % GRID_COLS;

        // Check whether we reached the goal
        if (current == goalIndex)
        {
            return ReconstructPath(
                parent,
                startIndex,
                goalIndex,
                path,
                pathLength
            );
        }

        // Explore all four neighbors
        for (int i = 0; i < 4; i++)
        {
            int newRow = row + rowMove[i];
            int newCol = col + colMove[i];

            // Check boundaries, obstacles and visited status
            if (IsInsideGrid(newRow, newCol) &&
                walkable[newRow][newCol] &&
                !visited[newRow][newCol])
            {
                // Mark as visited
                visited[newRow][newCol] = true;

                // Store parent
                int nextIndex = newRow * GRID_COLS + newCol;

                parent[newRow][newCol] = current;

                // Add neighbor to queue
                queue[rear++] = nextIndex;
            }
        }
    }

    // No path found
    return false;
}





bool FindPathDFS(
    const bool walkable[GRID_ROWS][GRID_COLS],
    GridCell start,
    GridCell goal,
    GridCell path[],
    int &pathLength)
{
    pathLength = 0;

    // Check boundaries
    if (!IsInsideGrid(start.row, start.col) ||
        !IsInsideGrid(goal.row, goal.col))
    {
        return false;
    }

    // Check whether start and goal are walkable
    if (!walkable[start.row][start.col] ||
        !walkable[goal.row][goal.col])
    {
        return false;
    }

    // Track visited cells
    bool visited[GRID_ROWS][GRID_COLS] = {};

    // Store parent of each cell
    int parent[GRID_ROWS][GRID_COLS];

    // Initialize parent array
    for (int r = 0; r < GRID_ROWS; r++)
    {
        for (int c = 0; c < GRID_COLS; c++)
        {
            parent[r][c] = -1;
        }
    }

    // Create manual stack
    int stack[MAX_PATH_CELLS];

    // Track the next direction to explore for each stack entry
    int nextDirection[MAX_PATH_CELLS];

    int top = 0;

    // Convert positions into integer indices
    int startIndex = start.row * GRID_COLS + start.col;
    int goalIndex = goal.row * GRID_COLS + goal.col;

    // Push starting cell
    stack[top] = startIndex;
    nextDirection[top] = 0;

    visited[start.row][start.col] = true;

    // Four movement directions
    int rowMove[] = {-1, 0, 1, 0};
    int colMove[] = {0, 1, 0, -1};

    // DFS traversal
    while (top >= 0)
    {
        int current = stack[top];

        int row = current / GRID_COLS;
        int col = current % GRID_COLS;

        // Check whether goal has been reached
        if (current == goalIndex)
        {
            return ReconstructPath(
                parent,
                startIndex,
                goalIndex,
                path,
                pathLength
            );
        }

        // If all four directions have been explored,
        // backtrack
        if (nextDirection[top] >= 4)
        {
            top--;
            continue;
        }

        // Explore the next direction
        int direction = nextDirection[top]++;

        int newRow = row + rowMove[direction];
        int newCol = col + colMove[direction];

        // Check boundaries, obstacles and visited status
        if (IsInsideGrid(newRow, newCol) &&
            walkable[newRow][newCol] &&
            !visited[newRow][newCol])
        {
            visited[newRow][newCol] = true;

            int nextIndex = newRow * GRID_COLS + newCol;

            // Remember parent
            parent[newRow][newCol] = current;

            // Push the new cell onto stack
            top++;

            stack[top] = nextIndex;
            nextDirection[top] = 0;
        }
    }

    // No path found
    return false;
}




