#include "Alien.h"

Alien::Alien(Vector2 startPosition, float movementSpeed, Color alienColor)
{
    position = startPosition;
    initialPosition = startPosition;

    speed = movementSpeed;

    color = alienColor;

    pathLength = 0;
    currentPathIndex = 0;
}