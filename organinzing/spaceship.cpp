
#include "Spaceship.h"


// Constructor
Spaceship::Spaceship(Vector2 startPosition)
{
    position = startPosition;
    velocity = {0, 0};

    radius = 15;

    maxHealth = 100;
    health = maxHealth;

    maxFuel = 100;
    fuel = maxFuel;

    acceleration = 200;
}


// Handle player input
void Spaceship::HandleInput(float dt)
{
    if (fuel <= 0)
        return;

    bool isMoving = false;

    if (IsKeyDown(KEY_RIGHT))
    {
        velocity.x += acceleration * dt;
        isMoving = true;
    }

    if (IsKeyDown(KEY_LEFT))
    {
        velocity.x -= acceleration * dt;
        isMoving = true;
    }

    if (IsKeyDown(KEY_UP))
    {
        velocity.y -= acceleration * dt;
        isMoving = true;
    }

    if (IsKeyDown(KEY_DOWN))
    {
        velocity.y += acceleration * dt;
        isMoving = true;
    }

    if (isMoving)
    {
        fuel -= 10 * dt;

        if (fuel < 0)
            fuel = 0;
    }
}


// Apply gravitational acceleration
void Spaceship::ApplyGravity(Vector2 gravity, float dt)
{
    velocity.x += gravity.x * dt;
    velocity.y += gravity.y * dt;
}


// Update spaceship position
void Spaceship::Update(float dt)
{
    position.x += velocity.x * dt;
    position.y += velocity.y * dt;
}


// Draw spaceship
void Spaceship::Draw()
{
    DrawCircleV(position, radius, RED);
}


// Getters
Vector2 Spaceship::GetPosition()
{
    return position;
}

float Spaceship::GetRadius()
{
    return radius;
}

float Spaceship::GetFuel()
{
    return fuel;
}

float Spaceship::GetHealth()
{
    return health;
}
