
#include "raylib.h"
#include "Spaceship.h"
#include "Planet.h"

int main()
{
    const int screenWidth = 1400;
    const int screenHeight = 800;

    InitWindow(screenWidth, screenHeight, "Gravity Bound");

    SetTargetFPS(60);

    // Create spaceship
    Spaceship player({200, 400});

    // Create planet
    Planet planet({900, 400}, 50, 3.0f, BLUE);

    while (!WindowShouldClose())
    {
        float dt = GetFrameTime();

        // Player controls
        player.HandleInput(dt);

        // Calculate gravity from planet
        Vector2 gravity = planet.CalculateGravity(
            player.GetPosition()
        );

        // Apply gravitational acceleration
        player.ApplyGravity(gravity, dt);

        // Update spaceship position
        player.Update(dt);

        // Drawing
        BeginDrawing();

        ClearBackground(BLACK);

        planet.Draw();
        player.Draw();

        DrawText("GRAVITY BOUND", 20, 20, 25, WHITE);

        DrawText(
            TextFormat("Fuel: %.1f", player.GetFuel()),
            20, 60, 20, GREEN
        );

        DrawText(
            TextFormat("Health: %.1f", player.GetHealth()),
            20, 90, 20, RED
        );

        DrawText("Use arrow keys to move", 20, 130, 18, LIGHTGRAY);

        EndDrawing();
    }

    CloseWindow();

    return 0;
}
