
#include "Wormhole.h"
#include <math.h>

// Constructor
Wormhole::Wormhole(Vector2 startPosition, float wormholeRadius)
{
    position = startPosition;
    radius = wormholeRadius;
}


// Draw animated wormhole
void Wormhole::Draw()
{
    float time = (float)GetTime();

    // Outer glowing layers
    DrawCircleV(position, radius, Fade(PURPLE, 0.15f));
    DrawCircleV(position, radius * 0.82f, Fade(SKYBLUE, 0.2f));

    // Dark center
    DrawCircleV(position, radius * 0.58f, BLACK);

    // Rotating rings
    DrawRing(
        position, radius * 0.55f, radius * 0.65f,
        time * 80, time * 80 + 240, 64,
        Fade(SKYBLUE, 0.9f)
    );

    DrawRing(
        position, radius * 0.68f, radius * 0.76f,
        -time * 100, -time * 100 + 220, 64,
        Fade(PURPLE, 0.9f)
    );

    DrawRing(
        position, radius * 0.80f, radius * 0.87f,
        time * 120, time * 120 + 180, 64,
        Fade(VIOLET, 0.8f)
    );

    // Outer boundary
    DrawCircleLines(
        (int)position.x,
        (int)position.y,
        radius,
        Fade(SKYBLUE, 0.7f)
    );

    // Rotating particles
    for (int i = 0; i < 8; i++)
    {
        float angle = time * 2.0f + i * (PI / 4);

        float x = position.x + cosf(angle) * (radius * 0.95f);
        float y = position.y + sinf(angle) * (radius * 0.95f);

        DrawCircle((int)x, (int)y, 3, SKYBLUE);
    }

    // Label
    DrawText(
        "WORMHOLE",
        (int)position.x - 55,
        (int)position.y + (int)radius + 13,
        20,
        SKYBLUE
    );
}


// Collision detection
bool Wormhole::CheckCollision(Vector2 objectPosition, float objectRadius)
{
    float dx = position.x - objectPosition.x;
    float dy = position.y - objectPosition.y;

    float distanceSquared = dx * dx + dy * dy;

    float collisionDistance = radius + objectRadius;

    return distanceSquared <= collisionDistance * collisionDistance;
}


// Getters
Vector2 Wormhole::GetPosition()
{
    return position;
}

float Wormhole::GetRadius()
{
    return radius;
}


Wormhole::Wormhole()
    : Wormhole({0, 0}, 1.0f)
{
}

void Wormhole::Configure(Vector2 position, float radius)
{
    *this = Wormhole(position, radius);
}