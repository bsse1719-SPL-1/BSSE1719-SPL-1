
#pragma once

#include "raylib.h"

class Spaceship
{
private:
    Vector2 position;
    Vector2 velocity;

    float radius;
    float health;
    float fuel;

    float maxHealth;
    float maxFuel;

    float acceleration;

public:
    // Constructor
    Spaceship(Vector2 startPosition);

    // Functions
    void HandleInput(float dt);
    void ApplyGravity(Vector2 gravity, float dt);
    void Update(float dt);
    void Draw();

    // Getters
    Vector2 GetPosition();
    float GetRadius();
    float GetFuel();
    float GetHealth();
};
