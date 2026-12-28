
#pragma once

#include "raylib.h"

class Planet;

class Asteroid
{
private:
    Vector2 position;
    Vector2 velocity;

    Vector2 initialPosition;
    Vector2 initialVelocity;

    float radius;
    float rotation;
    float rotationSpeed;
    float glowPhase;

public:
    Asteroid(Vector2 startPosition, float asteroidRadius,
             Vector2 startVelocity, float spinSpeed);

    void Update(Planet planets[], int planetCount, float dt);

    void Draw();

    bool CheckCollision(Vector2 shipPosition, float shipRadius);

    Vector2 GetPosition();

    void Reset();

    Asteroid();

    void Configure(
        Vector2 position,
        float radius,
        Vector2 velocity,
        float rotationSpeed
    );  
};
