#pragma once

#include "raylib.h"

class Planet
{
private:
    Vector2 position;
    float radius;
    float mass;
    Color color;

public:

    // Constructors
    Planet();
    Planet(
        Vector2 startPosition,
        float planetRadius,
        float planetMass,
        Color planetColor
    );

    // Configure an existing planet
    void Configure(
        Vector2 position,
        float radius,
        float mass,
        Color color
    );

    // Physics
    Vector2 CalculateGravity(Vector2 objectPosition);

    // Drawing
    void Draw();

    // Collision detection
    bool CheckCollision(Vector2 objectPosition, float objectRadius);

    // Getters
    Vector2 GetPosition();
    float GetRadius();
    float GetMass();
};