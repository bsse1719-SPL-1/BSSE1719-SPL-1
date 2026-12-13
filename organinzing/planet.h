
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
    // Constructor
    Planet(Vector2 startPosition, float planetRadius,
           float planetMass, Color planetColor);

    // Calculate gravitational acceleration
    Vector2 CalculateGravity(Vector2 objectPosition);

    // Draw planet
    void Draw();

    // Getters
    bool CheckCollision(Vector2 objectPosition, float objectRadius);
    Vector2 GetPosition();
    float GetRadius();
    float GetMass();
};
