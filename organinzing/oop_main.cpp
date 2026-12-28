
#include "raylib.h"
#include "spaceship.h"
#include "planet.h"
#include "wormhole.h"
#include "asteroid.h"
#include <math.h>
#include "Pathfinding.h"
#include "Alien.h"
#include "Menu.h"
#include "Level.h"

// Virtual game resolution
const int screenWidth = 1400;
const int screenHeight = 800;





void LoadLevel(
    int levelNumber,

    Spaceship &player,

    Planet planets[],
    int &planetCount,

    Asteroid asteroids[],
    int &asteroidCount,

    Alien aliens[],
    int &alienCount,

    Wormhole &wormhole,

    bool walkableGrid[GRID_ROWS][GRID_COLS],

    GridCell alienPaths[MAX_ALIENS][MAX_PATH_CELLS],
    int alienPathLengths[MAX_ALIENS],

    float pathRecalcTimers[MAX_ALIENS],
    GridCell lastPlayerGoal[MAX_ALIENS],
    bool hasPreviousGoal[MAX_ALIENS],

    bool &gameOver,
    bool &destinationReached,
    bool &outsideMap,
    float &damageCooldown
)



{
    // Validate level number
    if (levelNumber < 1 || levelNumber > LEVEL_COUNT)
        return;

    // Get selected level configuration
    const LevelConfig &config = levels[levelNumber - 1];


    // --------------------------------
    // RESET PLAYER
    // --------------------------------

    player.Reset(config.playerStart);


    // --------------------------------
    // LOAD PLANETS
    // --------------------------------

    planetCount = config.planetCount;

    for (int i = 0; i < planetCount; i++)
    {
        planets[i].Configure(
            config.planets[i].position,
            config.planets[i].radius,
            config.planets[i].mass,
            config.planets[i].color
        );
    }


    // --------------------------------
    // LOAD ASTEROIDS
    // --------------------------------

    asteroidCount = config.asteroidCount;

    for (int i = 0; i < asteroidCount; i++)
    {
        asteroids[i].Configure(
            config.asteroids[i].position,
            config.asteroids[i].radius,
            config.asteroids[i].velocity,
            config.asteroids[i].rotationSpeed
        );
    }


    // --------------------------------
    // LOAD ALIENS
    // --------------------------------

    alienCount = config.alienCount;

    for (int i = 0; i < alienCount; i++)
    {
        aliens[i].Configure(
            config.aliens[i].position,
            config.aliens[i].speed,
            config.aliens[i].color
        );
    }


    // --------------------------------
    // LOAD WORMHOLE
    // --------------------------------

    wormhole.Configure(
        config.wormholePosition,
        config.wormholeRadius
    );


    // --------------------------------
    // REBUILD PATHFINDING GRID
    // --------------------------------

    BuildWalkableGrid(
        planets,
        planetCount,
        walkableGrid
    );


    // --------------------------------
    // RESET ALIEN PATHFINDING
    // --------------------------------

    for (int i = 0; i < MAX_ALIENS; i++)
    {
        alienPathLengths[i] = 0;
        pathRecalcTimers[i] = 0.0f;
        hasPreviousGoal[i] = false;
    }


    // --------------------------------
    // RESET MISSION STATUS
    // --------------------------------

    gameOver = false;
    destinationReached = false;
    outsideMap = false;

    damageCooldown = 0.0f;
}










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
    int planetCount = 0;
    Planet planets[MAX_PLANETS];



        //          Create navigation grid


          bool walkableGrid[GRID_ROWS][GRID_COLS];

    // Build grid using planet positions
   
    

// Creating Aliens

    int alienCount = 0;

Alien aliens[MAX_ALIENS];

GridCell alienPaths[MAX_ALIENS][MAX_PATH_CELLS];

int alienPathLengths[MAX_ALIENS] = {0};

float pathRecalcTimers[MAX_ALIENS] = {0};

GridCell lastPlayerGoal[MAX_ALIENS];

bool hasPreviousGoal[MAX_ALIENS] = {false};












// Create asteroids
int asteroidCount = 0;

// Create moving asteroids
Asteroid asteroids[MAX_ASTEROIDS];      






    // Create wormhole
    Wormhole wormhole;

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

    // Load the first level when the application starts
    LoadLevel(
        1,
        player,
        planets, planetCount,
        asteroids, asteroidCount,
        aliens, alienCount,
        wormhole,
        walkableGrid,
        alienPaths,
        alienPathLengths,
        pathRecalcTimers,
        lastPlayerGoal,
        hasPreviousGoal,
        gameOver,
        destinationReached,
        outsideMap,
        damageCooldown
    );
    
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
            LoadLevel(
                selectedLevel,
                player,
                planets, planetCount,
                asteroids, asteroidCount,
                aliens, alienCount,
                wormhole,
                walkableGrid,
                alienPaths,
                alienPathLengths,
                pathRecalcTimers,
                lastPlayerGoal,
                hasPreviousGoal,
                gameOver,
                destinationReached,
                outsideMap,
                damageCooldown
            );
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
    // Check whether the selected level exists
    if (selectedLevel >= 1 &&
        selectedLevel <= LEVEL_COUNT &&
        levels[selectedLevel - 1].name != nullptr)
    {
        LoadLevel(
            selectedLevel,
            player,
            planets, planetCount,
            asteroids, asteroidCount,
            aliens, alienCount,
            wormhole,
            walkableGrid,
            alienPaths,
            alienPathLengths,
            pathRecalcTimers,
            lastPlayerGoal,
            hasPreviousGoal,
            gameOver,
            destinationReached,
            outsideMap,
            damageCooldown
        );

        hasStarted = true;
        currentState = PLAYING;
    }
    else
    {
        TraceLog(LOG_WARNING, "Selected level is not configured yet.");
    }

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
