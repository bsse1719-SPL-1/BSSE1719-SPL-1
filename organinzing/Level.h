#pragma once

#include "raylib.h"

// Maximum number of objects supported in a level
const int LEVEL_COUNT = 3;
const int MAX_PLANETS = 15;
const int MAX_ASTEROIDS = 15;
const int MAX_ALIENS = 5;


// Planet information
struct PlanetConfig
{
    Vector2 position;
    float radius;
    float mass;
    Color color;
};


// Asteroid information
struct AsteroidConfig
{
    Vector2 position;
    float radius;
    Vector2 velocity;
    float rotationSpeed;
};


// Alien information
struct AlienConfig
{
    Vector2 position;
    float speed;
    Color color;
};


// Complete level information
struct LevelConfig
{
    const char* name;

    Vector2 playerStart;

    Vector2 wormholePosition;
    float wormholeRadius;

    int planetCount;
    PlanetConfig planets[MAX_PLANETS];

    int asteroidCount;
    AsteroidConfig asteroids[MAX_ASTEROIDS];

    int alienCount;
    AlienConfig aliens[MAX_ALIENS];
};


// All available levels
extern const LevelConfig levels[LEVEL_COUNT];