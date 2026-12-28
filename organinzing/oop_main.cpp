
#include "raylib.h"
#include "spaceship.h"
#include "planet.h"
#include "wormhole.h"
#include "asteroid.h"
#include <math.h>
#include "Pathfinding.h"
#include "Alien.h"
#include "Menu.h"


// Virtual game resolution
const int screenWidth = 1400;
const int screenHeight = 800;

int main()
{
    // Start in fullscreen
    SetConfigFlags(FLAG_FULLSCREEN_MODE);
    InitWindow(0, 0, "Gravity Bound");
    // Disable Raylib's default ESC-to-exit behaviour
    SetExitKey(KEY_NULL);
    SetTargetFPS(60);


    // Create menu system
    Menu menu;


    // Load alien sprite
    Texture2D alienTexture = LoadTexture("alien.png");


    // Keep pixel art crisp
    if (alienTexture.id != 0)
    {
        SetTextureFilter(alienTexture, TEXTURE_FILTER_POINT);
    }
    else
    {
        TraceLog(LOG_ERROR, "Could not load alien.png!");
    }


    // Create virtual screen
    RenderTexture2D gameTarget = LoadRenderTexture(
        screenWidth, screenHeight
    );

    SetTextureFilter(gameTarget.texture, TEXTURE_FILTER_BILINEAR);

    // Create spaceship
    Spaceship player({200, 400});

    // Create planets
    const int planetCount = 11;

    Planet planets[planetCount] = {
        Planet({100, 230}, 20, 1.0f, GREEN),
        Planet({350, 450}, 10, 1.0f, BLUE),
        Planet({300, 300}, 20, 1.0f, PURPLE),
        Planet({400, 590}, 20, 2.0f, DARKBLUE),
        Planet({500, 480}, 30, 1.0f, RED),
        Planet({600, 311}, 20, 1.0f, SKYBLUE),
        Planet({700, 400}, 20, 1.0f, SKYBLUE),
        Planet({800, 190}, 50, 6.0f, SKYBLUE),
        Planet({900, 670}, 20, 1.0f, SKYBLUE),
        Planet({1000, 521}, 20, 1.0f, SKYBLUE),
        Planet({1200, 300}, 40, 6.0f, SKYBLUE)
    };




        //          Create navigation grid
    bool walkableGrid[GRID_ROWS][GRID_COLS];

    // Build grid using planet positions
    BuildWalkableGrid(
        planets,
        planetCount,
        walkableGrid
    );      


    // Temporary BFS test
    Vector2 alienStartPosition = {1350, 700};

    GridCell start = WorldToGrid(alienStartPosition);
    GridCell goal = WorldToGrid(player.GetPosition());

    // Array to store the calculated path
    GridCell testPath[MAX_PATH_CELLS];

    int testPathLength = 0;

    // Run BFS and DFS


  bool pathFound = FindPathDFS(
    walkableGrid,
    start,
    goal,
    testPath,
    testPathLength
    ); 
















// Create aliens
    const int alienCount = 2;



    // Starting positions
    Vector2 alienStartPositions[alienCount] = {
        {1375, 725},
        {25, 725}
    };



    // Create alien objects
    Alien aliens[alienCount] = {
        Alien(alienStartPositions[0], 100.0f, GREEN),
        Alien(alienStartPositions[1], 100.0f, PURPLE)
    };

    


    // Store individual paths for each alien
    GridCell alienPaths[alienCount][MAX_PATH_CELLS];

    int alienPathLengths[alienCount] = {0, 0};
  
  
    // Individual path recalculation timers
   
    float pathRecalcTimers[alienCount] = {0.0f, 0.0f};

    // Remember the last player grid cell
    GridCell lastPlayerGoal[alienCount];

    // Track whether each alien has received its first path
    bool hasPreviousGoal[alienCount] = {false, false};

    // Spaceship's initial destination
    GridCell playerGoal = WorldToGrid(player.GetPosition());




    // Alien 1 uses BFS
    GridCell alien1Start = WorldToGrid(alienStartPositions[0]);

    bool bfsFound = FindPathBFS(
        walkableGrid,
        alien1Start,
        playerGoal,
        alienPaths[0],
        alienPathLengths[0]
    );

    if (bfsFound)
    {
        aliens[0].SetPath(
            alienPaths[0],
            alienPathLengths[0]
        );
    }




    // Alien 2 uses DFS
    GridCell alien2Start = WorldToGrid(alienStartPositions[1]);

    bool dfsFound = FindPathDFS(
        walkableGrid,
        alien2Start,
        playerGoal,
        alienPaths[1],
        alienPathLengths[1]
    );

    if (dfsFound)
    {
        aliens[1].SetPath(
            alienPaths[1],
            alienPathLengths[1]
        );
    }








    // Create asteroids
    const int asteroidCount = 10;

    // Create moving asteroids
Asteroid asteroids[asteroidCount] = {

    Asteroid({220, 130}, 3, {30, 10}, 1.5f),
    Asteroid({480, 150}, 4, {-20, 25}, -2.0f),
    Asteroid({650, 700}, 2, {15, -30}, 1.0f),
    Asteroid({1100, 180}, 5, {-25, 15}, 2.5f),
    Asteroid({1200, 650}, 3.5, {20, -20}, -1.5f),
    Asteroid({230, 140}, 5, {-25, 15}, 2.5f),
    Asteroid({470, 155}, 5, {-25, 15}, 2.5f),
    Asteroid({670, 690}, 5, {-25, 15}, 2.5f),
    Asteroid({1100, 190}, 5, {-25, 15}, 2.5f),
    Asteroid({1190, 670}, 5, {-25, 15}, 2.5f),


};






    // Create wormhole
    Wormhole wormhole({1300, 400}, 55);

    bool gameOver = false;
    bool destinationReached = false;
    bool outsideMap = false;
    float damageCooldown = 0.0f;
        
    
    
    // Current game screen
    GameState currentState = MAIN_MENU;

    // Has the player started a game before?
    bool hasStarted = false;

    // Currently selected level
    int selectedLevel = 1;

    // Remember where the level selection screen was opened from
    GameState levelSelectReturnState = MAIN_MENU;

    // Controls application exit
    bool quitRequested = false;


    
    while (!WindowShouldClose() && !quitRequested)
    {
        // Toggle fullscreen with F11
        if (IsKeyPressed(KEY_F11))
        {
            ToggleFullscreen();
        }

       
        // ---------------------------------
        // MOUSE COORDINATE CONVERSION
        // ---------------------------------

        float displayWidth = (float)GetScreenWidth();
        float displayHeight = (float)GetScreenHeight();

        float scaleX = displayWidth / screenWidth;
        float scaleY = displayHeight / screenHeight;

        float scale = fminf(scaleX, scaleY);

        float scaledWidth = screenWidth * scale;
        float scaledHeight = screenHeight * scale;

        // Calculate black-bar offsets
        float offsetX = (displayWidth - scaledWidth) / 2.0f;
        float offsetY = (displayHeight - scaledHeight) / 2.0f;

        // Actual mouse position
        Vector2 actualMouse = GetMousePosition();

        // Convert into virtual game coordinates
        Vector2 virtualMouse = {
            (actualMouse.x - offsetX) / scale,
            (actualMouse.y - offsetY) / scale
        };

        // Mouse click detection
        bool mouseClicked = IsMouseButtonPressed(MOUSE_BUTTON_LEFT);

        // Menu action for this frame
        MenuAction menuAction = MENU_NONE;



        // Pause game using ESC
        if (currentState == PLAYING &&
            !gameOver &&
            !destinationReached &&
            !outsideMap &&
            IsKeyPressed(KEY_ESCAPE))
        {
            currentState = PAUSED;
        }

        // ---------------------------------
        // GAMEPLAY UPDATES
        // ---------------------------------


        if (currentState == PLAYING &&
            !gameOver && !destinationReached && !outsideMap)
        {
            float dt = GetFrameTime();
            if (damageCooldown > 0)
            {
                damageCooldown -= dt;
            }

            // Player controls
            player.HandleInput(dt);





             // Asteroid collision detection
            for (int i = 0; i < asteroidCount; i++)
            {
                if (asteroids[i].CheckCollision(
                    player.GetPosition(),
                    player.GetRadius()))
                {
                    if (damageCooldown <= 0)
                    {
                        player.TakeDamage(50);

                        damageCooldown = 1.0f;

                        // Check if health is depleted
                        if (player.GetHealth() <= 0)
                        {
                            gameOver = true;
                        }
                    }
                }
            }




            // Update asteroids using planetary gravity
            for (int i = 0; i < asteroidCount; i++)
            {
                asteroids[i].Update(planets, planetCount, dt);
            }




            // Check collision before gravity
            for (int i = 0; i < planetCount; i++)
            {
                if (planets[i].CheckCollision(
                    player.GetPosition(),
                    player.GetRadius()))
                {
                    gameOver = true;
                }
            }




           







            // Check map boundaries
            Vector2 position = player.GetPosition();

            if (position.x < 0 || position.x > screenWidth ||
                position.y < 0 || position.y > screenHeight)
            {
                outsideMap = true;
            }

            // Calculate total gravity
            Vector2 totalGravity = {0, 0};

            for (int i = 0; i < planetCount; i++)
            {
                Vector2 gravity = planets[i].CalculateGravity(
                    player.GetPosition()
                );

                totalGravity.x += gravity.x;
                totalGravity.y += gravity.y;
            }

            // Apply gravity
            player.ApplyGravity(totalGravity, dt);




            // Update spaceship
            player.Update(dt);




            // Dynamically update all aliens
            for (int i = 0; i < alienCount; i++)
            {
                pathRecalcTimers[i] -= dt;

                // Get player's current grid position
                GridCell playerGoal = WorldToGrid(player.GetPosition());

                // Check whether player entered a different grid cell
                bool goalChanged =
                    !hasPreviousGoal[i] ||
                    playerGoal.row != lastPlayerGoal[i].row ||
                    playerGoal.col != lastPlayerGoal[i].col;

                // Recalculate only when necessary
                if (goalChanged && pathRecalcTimers[i] <= 0.0f)
                {
                    // Get alien's current position
                    GridCell alienStart = WorldToGrid(
                        aliens[i].GetPosition()
                    );

                    alienPathLengths[i] = 0;

                    bool pathFound = false;

                    if (i == 0)
                    {
                        pathFound = FindPathBFS(
                            walkableGrid,
                            alienStart,
                            playerGoal,
                            alienPaths[i],
                            alienPathLengths[i]
                        );
                    }
                    else
                    {
                        pathFound = FindPathDFS(
                            walkableGrid,
                            alienStart,
                            playerGoal,
                            alienPaths[i],
                            alienPathLengths[i]
                        );
                    }

                    if (pathFound)
                    {
                        aliens[i].SetPath(
                            alienPaths[i],
                            alienPathLengths[i]
                        );
                    }
                    else
                    {
                        aliens[i].SetPath(alienPaths[i], 0);
                    }

                    // Remember the new destination
                    lastPlayerGoal[i] = playerGoal;
                    hasPreviousGoal[i] = true;

                    pathRecalcTimers[i] = 0.4f;
                }

                // Continue following the current path
                aliens[i].Update(dt);


                // Check collision with spaceship
                if (!gameOver && aliens[i].CheckCollision(
                player.GetPosition(),
                player.GetRadius()))
                {
                // Damage spaceship
                player.TakeDamage(33.0f);

                // Destroy the alien after collision
                aliens[i].Destroy();

                // Check if spaceship health is depleted
                if (player.GetHealth() <= 0)
                {
                    gameOver = true;
                }
            }

            }


            




            // Check collision after movement
            position = player.GetPosition();

            for (int i = 0; i < planetCount; i++)
            {
                if (planets[i].CheckCollision(
                    position,
                    player.GetRadius()))
                {
                    gameOver = true;
                }
            }







            // Check map boundaries again
            if (position.x < 0 || position.x > screenWidth ||
                position.y < 0 || position.y > screenHeight)
            {
                outsideMap = true;
            }

            // Check destination
            destinationReached = wormhole.CheckCollision(
                player.GetPosition(),
                player.GetRadius()
            );
        }

        // ---------------------------------
        // RESTART GAME
        // ---------------------------------

        if ((gameOver || destinationReached || outsideMap)
            && IsKeyPressed(KEY_R))
        {
            // Reset player
            player.Reset({200, 400});


            // Reset all aliens
            for (int i = 0; i < alienCount; i++)
            {
                aliens[i].Reset();

                pathRecalcTimers[i] = 0.0f;
                hasPreviousGoal[i] = false;
            }



            gameOver = false;
            destinationReached = false;
            outsideMap = false;



            // Reset asteroid positions and velocities
            for (int i = 0; i < asteroidCount; i++)
            {
                asteroids[i].Reset();
            }

            damageCooldown = 0.0f;



        }

        // ---------------------------------
        // DRAW GAME ON VIRTUAL SCREEN
        // ---------------------------------

        BeginTextureMode(gameTarget);

        ClearBackground(BLACK);


        // ---------------------------------
// MAIN MENU
// ---------------------------------

if (currentState == MAIN_MENU)
{
    menuAction = menu.DrawMainMenu(
        hasStarted,
        virtualMouse,
        mouseClicked
    );
}

// ---------------------------------
// LEVEL SELECTION
// ---------------------------------

else if (currentState == LEVEL_SELECT)
{
    menuAction = menu.DrawLevelSelect(
        virtualMouse,
        mouseClicked,
        selectedLevel
    );
}

// ---------------------------------
// GAMEPLAY AND PAUSE SCREEN
// ---------------------------------

else
{
    
        // Draw planets
        for (int i = 0; i < planetCount; i++)
        {
            planets[i].Draw();
        }


        //                                      Draw asteroids
        for (int i = 0; i < asteroidCount; i++)
        {
            asteroids[i].Draw();
        }
        


        //                                      Draw all aliens
        for (int i = 0; i < alienCount; i++)
        {
            aliens[i].Draw(alienTexture);
        }


       







        // Draw spaceship
        player.Draw();

        // Game title
DrawText("GRAVITY BOUND", 30, 25, 28, WHITE);

// BAR DIMENSIONS
int barWidth = 220;
int barHeight = 16;

// FUEL BAR
float fuel = player.GetFuel();
float maxFuel = 100.0f;

float fuelRatio = fuel / maxFuel;

DrawText("FUEL", 30, 75, 18, SKYBLUE);

DrawRectangle(30, 100, barWidth, barHeight, DARKGRAY);

DrawRectangle(
    30, 100,
    (int)(barWidth * fuelRatio),
    barHeight,
    SKYBLUE
);

DrawRectangleLines(30, 100, barWidth, barHeight, WHITE);

DrawText(
    TextFormat("%.0f / %.0f", fuel, maxFuel),
    260, 98, 18, WHITE
);

// HEALTH BAR
float health = player.GetHealth();
float maxHealth = 100.0f;

float healthRatio = health / maxHealth;

        DrawText("HEALTH", 30, 140, 18, GREEN);

        DrawRectangle(30, 165, barWidth, barHeight, DARKGRAY);

        DrawRectangle(
            30, 165,
            (int)(barWidth * healthRatio), barHeight, GREEN);

        DrawRectangleLines(30, 165, barWidth, barHeight, WHITE);

        DrawText(
            TextFormat("%.0f / %.0f", health, maxHealth),
            260, 163, 18, WHITE
        );

        // Controls
        DrawText("Use arrow keys to move", 30, 205, 18, LIGHTGRAY);

        // Draw wormhole
        wormhole.Draw();

        // ---------------------------------
        // DESTINATION REACHED
        // ---------------------------------

        if (destinationReached)
        {
            float pulse = 1.0f + 0.06f * sinf(GetTime() * 6.0f);
            float alpha = 0.65f + 0.35f * sinf(GetTime() * 5.0f);

            int centerX = screenWidth / 2;
            int centerY = screenHeight / 2;

            const char* title = "MISSION COMPLETE!";

            int titleSize = (int)(42 * pulse);
            int titleWidth = MeasureText(title, titleSize);

            // Green glow
            DrawText(
                title,
                centerX - titleWidth / 2 - 2,
                centerY - 67,
                titleSize,
                Fade(GREEN, 0.25f)
            );

            DrawText(
                title,
                centerX - titleWidth / 2,
                centerY - 65,
                titleSize,
                Fade(GREEN, alpha)
            );

            const char* subtitle = "DESTINATION REACHED";
            int subtitleWidth = MeasureText(subtitle, 20);

            DrawText(
                subtitle,
                centerX - subtitleWidth / 2,
                centerY + 5,
                20,
                RAYWHITE
            );

            const char* restart = "[ R ]  RESTART MISSION";
            int restartWidth = MeasureText(restart, 18);

            DrawText(
                restart,
                centerX - restartWidth / 2,
                centerY + 65,
                18,
                Fade(GOLD, alpha)
            );
        }

        // ---------------------------------
        // GAME OVER - COLLISION
        // ---------------------------------

        if (gameOver)
        {
            DrawRectangle(
                0, 0, screenWidth, screenHeight,
                Fade(BLACK, 0.7f)
            );

            float pulse = sinf(GetTime() * 5.0f);

            int fontSize = 45 + (int)(8 * (1.0f + pulse));

            Color alertColor = pulse > 0 ? RED : ORANGE;

            const char* message = "GAME OVER";
            int textWidth = MeasureText(message, fontSize);

            DrawText(
                message,
                (screenWidth - textWidth) / 2,
                340,
                fontSize,
                alertColor
            );

            const char* subtitle = "Your ship was destroyed!";
            int subtitleWidth = MeasureText(subtitle, 24);

            DrawText(
                subtitle,
                (screenWidth - subtitleWidth) / 2,
                410,
                24,
                WHITE
            );

            const char* restart = "PRESS R TO RESTART";
            int restartWidth = MeasureText(restart, 22);

            DrawText(
                restart,
                (screenWidth - restartWidth) / 2,
                480,
                22,
                GOLD
            );
        }

        // ---------------------------------
        // GAME OVER - OUTSIDE MAP
        // ---------------------------------

        if (outsideMap)
        {
            DrawRectangle(
                0, 0, screenWidth, screenHeight,
                Fade(BLACK, 0.7f)
            );

            float pulse = sinf(GetTime() * 5.0f);

            int fontSize = 45 + (int)(8 * (1.0f + pulse));

            Color alertColor = pulse > 0 ? RED : ORANGE;

            const char* message = "GAME OVER";
            int textWidth = MeasureText(message, fontSize);

            DrawText(
                message,
                (screenWidth - textWidth) / 2,
                340,
                fontSize,
                alertColor
            );

            const char* subtitle = "You went outside the map!";
            int subtitleWidth = MeasureText(subtitle, 24);

            DrawText(
                subtitle,
                (screenWidth - subtitleWidth) / 2,
                410,
                24,
                WHITE
            );

            const char* restart = "PRESS R TO RESTART";
            int restartWidth = MeasureText(restart, 22);

            DrawText(
                restart,
                (screenWidth - restartWidth) / 2,
                480,
                22,
                GOLD
            );
        }
        // Draw pause menu over the frozen game
        if (currentState == PAUSED)
        {
            menuAction = menu.DrawPauseMenu(
                virtualMouse,
                mouseClicked
            );
        }
    }
        EndTextureMode();









// ---------------------------------
// HANDLE MENU ACTIONS
// ---------------------------------

switch (menuAction)
{
    case MENU_START:
    {
        hasStarted = true;
        currentState = PLAYING;
        break;
    }

    case MENU_RESUME:
    {
        hasStarted = true;
        currentState = PLAYING;
        break;
    }

    case MENU_OPEN_LEVELS:
    {
        levelSelectReturnState = currentState;
        currentState = LEVEL_SELECT;
        break;
    }

    case MENU_SELECT_LEVEL:
    {
        hasStarted = true;

        // Temporary: actual level loading comes later
        currentState = PLAYING;
        break;
    }

    case MENU_BACK:
    {
        currentState = levelSelectReturnState;
        break;
    }

    case MENU_MAIN_MENU:
    {
        hasStarted = true;
        currentState = MAIN_MENU;
        break;
    }

    case MENU_QUIT:
    {
        quitRequested = true;
        break;
    }

    default:
        break;
}















        // ---------------------------------
        // DISPLAY SCALED GAME ON MONITOR
        // ---------------------------------

        BeginDrawing();

        ClearBackground(BLACK);





        // Center the game on the monitor
        Rectangle source = {
            0, 0,
            (float)gameTarget.texture.width,
            -(float)gameTarget.texture.height
        };

        // Center the game on the monitor
        Rectangle destination = {
            offsetX,
            offsetY,
            scaledWidth,
            scaledHeight
        };

        DrawTexturePro(
            gameTarget.texture,
            source,
            destination,
            {0, 0},
            0.0f,
            WHITE
        );

        EndDrawing();
    }

    // Cleanup

    UnloadTexture(alienTexture);

    UnloadRenderTexture(gameTarget);

    CloseWindow();

    return 0;
}
