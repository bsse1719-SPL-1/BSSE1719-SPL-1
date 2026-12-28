#pragma once

#include "raylib.h"
#include "Pathfinding.h"

class Alien
{
private:

    // Position
    Vector2 position;
    Vector2 initialPosition;

    // Movement
    float speed;

    // Appearance and state
    Color color;
    bool alive;


    // Pathfinding
    GridCell path[MAX_PATH_CELLS];

    int pathLength;
    int currentPathIndex;
   

public:

    // Constructor
    Alien(Vector2 startPosition, float movementSpeed, Color alienColor);




    // Receive a path from BFS or DFS
    void SetPath(const GridCell newPath[], int newPathLength);



    // Check collision with spaceship
    bool CheckCollision(Vector2 shipPosition, float shipRadius);

    

    // Destroy alien
    void Destroy();



    // Draw alien using PNG texture
    void Draw(Texture2D alienTexture);

    // Get alien's current position
    Vector2 GetPosition();

    // Update alien movement
    void Update(float dt);

    // Reset alien to original position
    void Reset();


    Alien();

    void Configure(
        Vector2 position,
        float speed,
        Color color
    );

};


