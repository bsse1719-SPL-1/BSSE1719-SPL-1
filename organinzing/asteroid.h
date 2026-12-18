
#pragma once

#include "raylib.h"

class Asteroid
{
private:
    Vector2 position;
    float radius;
    Color color;

public:
    Asteroid(Vector2 startPosition, float asteroidRadius);

    void Draw();

    bool CheckCollision(Vector2 shipPosition, float shipRadius);
};
