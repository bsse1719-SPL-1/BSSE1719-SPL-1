#pragma once

#include "raylib.h"
#include "Pathfinding.h"

class Alien
{
private:

    // Position
    Vector2 position;
    Vector2 initialPosition;

    // Movement
    float speed;

    // Appearance
    Color color;

    // Pathfinding
    GridCell path[MAX_PATH_CELLS];

    int pathLength;
    int currentPathIndex;


public:

    // Constructor
    Alien(Vector2 startPosition, float movementSpeed, Color alienColor);

};