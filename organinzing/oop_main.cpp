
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
    const int planetCount = 10;

Planet planets[planetCount] = {
    Planet({100, 230}, 20, 1.0f, GREEN),
    Planet({350, 450}, 10, 1.0f, BLUE),
    Planet({300, 300}, 20, 1.0f, PURPLE),
    Planet({400, 590}, 20, 2.0f, DARKBLUE),
    Planet({500, 480}, 30, 1.0f, RED),
    Planet({600, 311}, 20, 1.0f, SKYBLUE),
    Planet({700, 400}, 20, 1.0f, SKYBLUE),
    Planet({800, 190}, 50, 1.0f, SKYBLUE),
    Planet({900, 670}, 20, 1.0f, SKYBLUE),
    Planet({1000, 521}, 20, 1.0f, SKYBLUE)
};

    while (!WindowShouldClose())
    {
        float dt = GetFrameTime();

        // Player controls
        player.HandleInput(dt);

        // Calculate gravity from planet
        Vector2 totalGravity = {0, 0};

        for (int i = 0; i < planetCount; i++)
        {
            Vector2 gravity = planets[i].CalculateGravity(
                player.GetPosition()
            );

            totalGravity.x += gravity.x;
            totalGravity.y += gravity.y;
        }

        player.ApplyGravity(totalGravity, dt);

        // Update spaceship position
        player.Update(dt);
        
        
        
        
        //Collition Detection
        for (int i = 0; i < planetCount; i++){
            if (planets[i].CheckCollision(
                player.GetPosition(),
                player.GetRadius()))
            {
                // Temporary collision indicator
                DrawText("COLLISION!", 600, 400, 30, RED);
            }
        }




        // Drawing
        BeginDrawing();

        ClearBackground(BLACK);


        for (int i = 0; i < planetCount; i++)
        {
            planets[i].Draw();
        }

        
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
