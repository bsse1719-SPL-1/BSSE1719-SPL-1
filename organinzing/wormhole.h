
#pragma once

#include "raylib.h"

class Wormhole
{
private:
    Vector2 position;
    float radius;

public:
    // Constructor
    Wormhole(Vector2 startPosition, float wormholeRadius);

    // Drawing
    void Draw();

    // Collision detection
    bool CheckCollision(Vector2 objectPosition, float objectRadius);

    // Getter
    Vector2 GetPosition();
    float GetRadius();


    Wormhole();

    void Configure(Vector2 position, float radius);
};
