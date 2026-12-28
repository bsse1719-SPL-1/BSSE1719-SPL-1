
#include "Planet.h"
#include <math.h>

// Gravitational strength for our game
const float GRAVITY_STRENGTH = 1000000.0f;


// Constructor
Planet::Planet(Vector2 startPosition, float planetRadius,
               float planetMass, Color planetColor)
{
    position = startPosition;
    radius = planetRadius;
    mass = planetMass;
    color = planetColor;
}


// Calculate gravitational acceleration
Vector2 Planet::CalculateGravity(Vector2 objectPosition)
{
    float dx = position.x - objectPosition.x;
    float dy = position.y - objectPosition.y;

    float distanceSquared = dx * dx + dy * dy;

    // Avoid division by zero
    if (distanceSquared < 0.0001f)
        return {0, 0};

    float distance = sqrtf(distanceSquared);

    // Prevent excessively large gravity near the planet
    float effectiveDistanceSquared = distanceSquared;

    if (effectiveDistanceSquared < radius * radius)
        effectiveDistanceSquared = radius * radius;

    // Calculate gravitational acceleration
    float gravityMagnitude =
        (GRAVITY_STRENGTH * mass) / effectiveDistanceSquared;

    // Calculate direction
    Vector2 gravity;

    gravity.x = (dx / distance) * gravityMagnitude;
    gravity.y = (dy / distance) * gravityMagnitude;

    return gravity;
}





bool Planet::CheckCollision(Vector2 objectPosition, float objectRadius)
{
    float dx = position.x - objectPosition.x;
    float dy = position.y - objectPosition.y;

    float distanceSquared = dx * dx + dy * dy;

    float collisionDistance = radius + objectRadius;

    return distanceSquared <= collisionDistance * collisionDistance;
}




// Draw planet
void Planet::Draw()
{
    DrawCircleV(position, radius, color);
}


// Getters
Vector2 Planet::GetPosition()
{
    return position;
}

float Planet::GetRadius()
{
    return radius;
}

float Planet::GetMass()
{
    return mass;
}



// Default constructor
Planet::Planet()
{
    position = {0, 0};
    radius = 1.0f;
    mass = 1.0f;
    color = WHITE;
}


// Configure an existing planet
void Planet::Configure(
    Vector2 position,
    float radius,
    float mass,
    Color color
)
{
    this->position = position;
    this->radius = radius;
    this->mass = mass;
    this->color = color;
}