#pragma once

#include "raylib.h"
#include "GameState.h"

enum MenuAction
{
    MENU_NONE,
    MENU_START,
    MENU_OPEN_LEVELS,
    MENU_QUIT,
    MENU_RESUME,
    MENU_MAIN_MENU,
    MENU_SELECT_LEVEL,
    MENU_BACK
};


class Menu
{
public:

    // Draw and handle main menu
    MenuAction DrawMainMenu(
        bool hasStarted,
        Vector2 mousePosition,
        bool mouseClicked
    );



    // Draw and handle pause menu
    MenuAction DrawPauseMenu(
    Vector2 mousePosition,
    bool mouseClicked
    );


    // Draw and handle level selection screen
    MenuAction DrawLevelSelect(
        Vector2 mousePosition,
        bool mouseClicked,
        int &selectedLevel
    );

};



