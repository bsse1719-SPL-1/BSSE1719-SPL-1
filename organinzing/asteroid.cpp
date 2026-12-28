
#include "Asteroid.h"
#include "Planet.h"
#include <math.h>

// Constructor
Asteroid::Asteroid(Vector2 startPosition, float asteroidRadius,
                   Vector2 startVelocity, float spinSpeed)
{
    position = startPosition;
    initialPosition = startPosition;

    velocity = startVelocity;
    initialVelocity = startVelocity;

    radius = asteroidRadius;

    rotation = 0;
    rotationSpeed = spinSpeed;

    glowPhase = 0;
}


// Apply gravity and update movement
void Asteroid::Update(Planet planets[], int planetCount, float dt)
{
    Vector2 totalGravity = {0, 0};

    // Calculate gravity from every planet
    for (int i = 0; i < planetCount; i++)
    {
        Vector2 gravity = planets[i].CalculateGravity(position);

        totalGravity.x += gravity.x;
        totalGravity.y += gravity.y;
    }

    // Update velocity
    velocity.x += totalGravity.x * dt;
    velocity.y += totalGravity.y * dt;

    // Update position
    position.x += velocity.x * dt;
    position.y += velocity.y * dt;

    // Rotate asteroid
    rotation += rotationSpeed * dt;

    // Animate glow
    glowPhase += dt * 3.0f;
}


// Draw asteroid
void Asteroid::Draw()
{
    // Pulsating yellow glow
    float pulse = 0.5f + 0.5f * sinf(glowPhase);

    DrawCircleV(
        position,
        radius * 2.5f,
        Fade(ORANGE, 0.06f + pulse * 0.04f)
    );

    DrawCircleV(
        position,
        radius * 1.8f,
        Fade(GOLD, 0.10f + pulse * 0.06f)
    );

    DrawCircleV(
        position,
        radius * 1.3f,
        Fade(YELLOW, 0.08f)
    );


    // Irregular rocky asteroid shape
    const int sides = 9;

    const float shape[sides] = {
        0.85f, 1.0f, 0.9f,
        1.05f, 0.8f, 1.0f,
        0.9f, 1.05f, 0.85f
    };

    Vector2 points[sides];

    for (int i = 0; i < sides; i++)
    {
        float angle = rotation + (2 * PI * i / sides);

        points[i] = {
            position.x + cosf(angle) * radius * shape[i],
            position.y + sinf(angle) * radius * shape[i]
        };
    }

    Color rockColor = {105, 108, 112, 255};
    Color outlineColor = {55, 58, 62, 255};

    // Fill asteroid
    for (int i = 0; i < sides; i++)
    {
        DrawTriangle(
            position,
            points[i],
            points[(i + 1) % sides],
            rockColor
        );
    }

    // Rocky outline
    for (int i = 0; i < sides; i++)
    {
        DrawLineV(
            points[i],
            points[(i + 1) % sides],
            outlineColor
        );
    }

    // Surface details / craters
    DrawCircleV(
        {
            position.x + cosf(rotation + 1.0f) * radius * 0.3f,
            position.y + sinf(rotation + 1.0f) * radius * 0.3f
        },
        radius * 0.16f,
        DARKGRAY
    );

    DrawCircleV(
        {
            position.x + cosf(rotation + 3.5f) * radius * 0.35f,
            position.y + sinf(rotation + 3.5f) * radius * 0.35f
        },
        radius * 0.10f,
        LIGHTGRAY
    );
}


// Collision detection
bool Asteroid::CheckCollision(Vector2 shipPosition, float shipRadius)
{
    return CheckCollisionCircles(
        position, radius,
        shipPosition, shipRadius
    );
}


// Get position
Vector2 Asteroid::GetPosition()
{
    return position;
}


// Reset asteroid
void Asteroid::Reset()
{
    position = initialPosition;
    velocity = initialVelocity;

    rotation = 0;
    glowPhase = 0;
}










Asteroid::Asteroid()
    : Asteroid({0, 0}, 1.0f, {0, 0}, 0.0f)
{
}

void Asteroid::Configure(
    Vector2 position,
    float radius,
    Vector2 velocity,
    float rotationSpeed
)
{
    *this = Asteroid(
        position,
        radius,
        velocity,
        rotationSpeed
    );
}