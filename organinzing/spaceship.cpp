
#include "Spaceship.h"


// Constructor
Spaceship::Spaceship(Vector2 startPosition)
{
    position = startPosition;
    velocity = {0, 0};

    radius = 10;

    maxHealth = 100;
    health = maxHealth;

    maxFuel = 100;
    fuel = maxFuel;

    acceleration = 250;

    fuelConsumption = 25;
    fuelRegeneration = 12;
}


// Handle player input
void Spaceship::HandleInput(float dt)
{
    bool isMoving = false;

    if (IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_D) ||
        IsKeyDown(KEY_LEFT)  || IsKeyDown(KEY_A) ||
        IsKeyDown(KEY_UP)    || IsKeyDown(KEY_W) ||
        IsKeyDown(KEY_DOWN)  || IsKeyDown(KEY_S))
    {
        isMoving = true;
    }

    if (isMoving && fuel > 0)
    {
        if (IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_D))
            velocity.x += acceleration * dt;

        if (IsKeyDown(KEY_LEFT) || IsKeyDown(KEY_A))
            velocity.x -= acceleration * dt;

        if (IsKeyDown(KEY_DOWN) || IsKeyDown(KEY_S))
            velocity.y += acceleration * dt;

        if (IsKeyDown(KEY_UP) || IsKeyDown(KEY_W))
            velocity.y -= acceleration * dt;

        fuel -= fuelConsumption * dt;

        if (fuel < 0)
            fuel = 0;
    }
    else
    {
        RegenerateFuel(dt);
    }
}


// Regenerate fuel
void Spaceship::RegenerateFuel(float dt)
{
    fuel += fuelRegeneration * dt;

    if (fuel > maxFuel)
        fuel = maxFuel;
}


// Apply damage to the ship
void Spaceship::TakeDamage(float damage)
{
    health -= damage;

    if (health < 0)
    {
        health = 0;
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


// Reset game
void Spaceship::Reset(Vector2 startPosition)
{
    position = startPosition;
    velocity = {0, 0};

    health = maxHealth;
    fuel = maxFuel;
}


// Draw spaceship
void Spaceship::Draw()
{
    float size = radius * 2;

    // Main body
    DrawTriangle(
        {position.x + size, position.y},
        {position.x - size * 0.7f, position.y - size * 0.5f},
        {position.x - size * 0.7f, position.y + size * 0.5f},
        LIGHTGRAY
    );

    // Upper wing
    DrawTriangle(
        {position.x - size * 0.2f, position.y - size * 0.3f},
        {position.x - size * 0.8f, position.y - size},
        {position.x - size * 0.6f, position.y},
        BLUE
    );

    // Lower wing
    DrawTriangle(
        {position.x - size * 0.2f, position.y + size * 0.3f},
        {position.x - size * 0.8f, position.y + size},
        {position.x - size * 0.6f, position.y},
        BLUE
    );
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
