
#include "Asteroid.h"
#include <math.h>

Asteroid::Asteroid(Vector2 startPosition, float asteroidRadius)
{
    position = startPosition;
    radius = asteroidRadius;
    color = GRAY;
}

void Asteroid::Draw()
{
    // Draw irregular rocky shape
    const int sides = 9;

    Vector2 points[sides];

    for (int i = 0; i < sides; i++)
    {
        float angle = (2 * PI * i) / sides;

        // Slight variation in each vertex
        float variation = (i % 2 == 0) ? 0.85f : 1.0f;

        points[i] = {
            position.x + cosf(angle) * radius * variation,
            position.y + sinf(angle) * radius * variation
        };
    }

    // Draw asteroid body
    for (int i = 0; i < sides; i++)
    {
        DrawTriangle(
            position,
            points[i],
            points[(i + 1) % sides],
            color
        );
    }

    // Outline
    for (int i = 0; i < sides; i++)
    {
        DrawLineV(
            points[i],
            points[(i + 1) % sides],
            DARKGRAY
        );
    }

    // Small surface details
    DrawCircle(
        position.x - radius * 0.25f,
        position.y - radius * 0.15f,
        radius * 0.18f,
        DARKGRAY
    );
}

bool Asteroid::CheckCollision(Vector2 shipPosition, float shipRadius)
{
    return CheckCollisionCircles(
        position, radius,
        shipPosition, shipRadius
    );
}
