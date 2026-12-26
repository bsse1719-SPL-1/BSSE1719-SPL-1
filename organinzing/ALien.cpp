#include "Alien.h"
#include <math.h>






Alien::Alien(Vector2 startPosition, float movementSpeed, Color alienColor)
{
    position = startPosition;
    initialPosition = startPosition;

    speed = movementSpeed;

    color = alienColor;

    pathLength = 0;
    currentPathIndex = 0;
}



void Alien::SetPath(const GridCell newPath[], int newPathLength)
{
    // Reset current path information
    pathLength = 0;
    currentPathIndex = 0;

    // Check whether the path is valid
    if (newPathLength <= 0)
    {
        return;
    }

    // Prevent exceeding our array capacity
    if (newPathLength > MAX_PATH_CELLS)
    {
        newPathLength = MAX_PATH_CELLS;
    }

    // Copy the new path into the alien's path array
    for (int i = 0; i < newPathLength; i++)
    {
        path[i] = newPath[i];
    }

    pathLength = newPathLength;

    // Skip the starting cell and move toward the next cell
    currentPathIndex = (pathLength > 1) ? 1 : pathLength;
}










void Alien::Draw(Texture2D alienTexture)
{
    // Desired sprite size
    float spriteWidth = 130.0f;
    float spriteHeight = 100.0f;

    // Original PNG dimensions
    Rectangle source = {
        0, 0,
        (float)alienTexture.width,
        (float)alienTexture.height
    };

    // Position and size on screen
    Rectangle destination = {
    position.x,
    position.y,
    spriteWidth,
    spriteHeight
    };

    // Draw from the center of the alien
    Vector2 origin = {
    spriteWidth / 2.0f,
    spriteHeight / 2.0f
    };

    DrawTexturePro(
        alienTexture,
        source,
        destination,
        origin,
        0.0f,
        WHITE
    );
}


Vector2 Alien::GetPosition()
{
    return position;
}


void Alien::Update(float dt)
{
    // No path available
    if (pathLength <= 0)
    {
        return;
    }

    // Check whether the alien has completed its path
    if (currentPathIndex >= pathLength)
    {
        return;
    }

    // Get the next grid cell
    Vector2 target = GridToWorld(path[currentPathIndex]);

    // Calculate distance to target
    float dx = target.x - position.x;
    float dy = target.y - position.y;

    float distance = sqrtf(dx * dx + dy * dy);

    // Calculate movement distance for this frame
    float moveDistance = speed * dt;

    // Check whether the alien has reached the target
    if (distance <= moveDistance || distance < 0.5f)
    {
        // Snap to target position
        position = target;

        // Move to the next cell in the path
        currentPathIndex++;
    }
    else
    {
        // Move smoothly toward the target
        position.x += (dx / distance) * moveDistance;
        position.y += (dy / distance) * moveDistance;
    }
}




void Alien::Reset()
{
    // Restore original position
    position = initialPosition;

    // Clear previous path
    pathLength = 0;

    // Reset path index
    currentPathIndex = 0;
}