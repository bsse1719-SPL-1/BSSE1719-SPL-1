#include "Menu.h"



MenuAction Menu::DrawMainMenu(
    bool hasStarted,
    Vector2 mousePosition,
    bool mouseClicked)
{
    // Menu title
    const char* title = "GRAVITY BOUND";

    int titleWidth = MeasureText(title, 60);

    DrawText(
        title,
        (1400 - titleWidth) / 2,
        170,
        60,
        SKYBLUE
    );

    // Subtitle
    const char* subtitle = "A SPACE NAVIGATION EXPERIENCE";

    int subtitleWidth = MeasureText(subtitle, 20);

    DrawText(
        subtitle,
        (1400 - subtitleWidth) / 2,
        245,
        20,
        LIGHTGRAY
    );


    // Button dimensions
    float buttonWidth = 360;
    float buttonHeight = 65;

    float buttonX = (1400 - buttonWidth) / 2;


    // Button positions
    Rectangle startButton = {
        buttonX, 340, buttonWidth, buttonHeight
    };

    Rectangle levelsButton = {
        buttonX, 435, buttonWidth, buttonHeight
    };

    Rectangle quitButton = {
        buttonX, 530, buttonWidth, buttonHeight
    };


    // Check mouse hovering
    bool startHover = CheckCollisionPointRec(
        mousePosition, startButton
    );

    bool levelsHover = CheckCollisionPointRec(
        mousePosition, levelsButton
    );

    bool quitHover = CheckCollisionPointRec(
        mousePosition, quitButton
    );


    // Button colors
    Color normalColor = {15, 30, 48, 255};
    Color hoverColor = {25, 75, 105, 255};


    // Draw START / RESUME button
    DrawRectangleRec(
        startButton,
        startHover ? hoverColor : normalColor
    );

    DrawRectangleLinesEx(
        startButton, 2,
        startHover ? SKYBLUE : DARKGRAY
    );

    const char* startText = hasStarted ? "RESUME" : "START";

    int startTextWidth = MeasureText(startText, 25);

    DrawText(
        startText,
        700 - startTextWidth / 2,
        360,
        25,
        WHITE
    );


    // Draw LEVELS button
    DrawRectangleRec(
        levelsButton,
        levelsHover ? hoverColor : normalColor
    );

    DrawRectangleLinesEx(
        levelsButton, 2,
        levelsHover ? SKYBLUE : DARKGRAY
    );

    const char* levelsText = "LEVELS";

    int levelsTextWidth = MeasureText(levelsText, 25);

    DrawText(
        levelsText,
        700 - levelsTextWidth / 2,
        455,
        25,
        WHITE
    );


    // Draw QUIT button
    DrawRectangleRec(
        quitButton,
        quitHover ? hoverColor : normalColor
    );

    DrawRectangleLinesEx(
        quitButton, 2,
        quitHover ? SKYBLUE : DARKGRAY
    );

    const char* quitText = "QUIT";

    int quitTextWidth = MeasureText(quitText, 25);

    DrawText(
        quitText,
        700 - quitTextWidth / 2,
        550,
        25,
        WHITE
    );


    // Determine which button was clicked
    if (mouseClicked)
    {
        if (startHover)
        {
            return hasStarted ? MENU_RESUME : MENU_START;
        }

        if (levelsHover)
        {
            return MENU_OPEN_LEVELS;
        }

        if (quitHover)
        {
            return MENU_QUIT;
        }
    }

    return MENU_NONE;
}






MenuAction Menu::DrawPauseMenu(
    Vector2 mousePosition,
    bool mouseClicked)
{
    // Dark transparent overlay
    DrawRectangle(
        0, 0, 1400, 800,
        Fade(BLACK, 0.75f)
    );

    // Pause title
    const char* title = "GAME PAUSED";

    int titleWidth = MeasureText(title, 50);

    DrawText(
        title,
        (1400 - titleWidth) / 2,
        190,
        50,
        SKYBLUE
    );


    // Button dimensions
    float buttonWidth = 340;
    float buttonHeight = 60;

    float buttonX = (1400 - buttonWidth) / 2;


    // Button positions
    Rectangle resumeButton = {
        buttonX, 320, buttonWidth, buttonHeight
    };

    Rectangle levelsButton = {
        buttonX, 410, buttonWidth, buttonHeight
    };

    Rectangle mainMenuButton = {
        buttonX, 500, buttonWidth, buttonHeight
    };


    // Check mouse hovering
    bool resumeHover = CheckCollisionPointRec(
        mousePosition, resumeButton
    );

    bool levelsHover = CheckCollisionPointRec(
        mousePosition, levelsButton
    );

    bool mainMenuHover = CheckCollisionPointRec(
        mousePosition, mainMenuButton
    );


    // Button colors
    Color normalColor = {15, 30, 48, 255};
    Color hoverColor = {25, 75, 105, 255};


    // RESUME button
    DrawRectangleRec(
        resumeButton,
        resumeHover ? hoverColor : normalColor
    );

    DrawRectangleLinesEx(
        resumeButton, 2,
        resumeHover ? SKYBLUE : DARKGRAY
    );

    const char* resumeText = "RESUME";
    int resumeWidth = MeasureText(resumeText, 24);

    DrawText(
        resumeText,
        700 - resumeWidth / 2,
        337,
        24,
        WHITE
    );


    // LEVELS button
    DrawRectangleRec(
        levelsButton,
        levelsHover ? hoverColor : normalColor
    );

    DrawRectangleLinesEx(
        levelsButton, 2,
        levelsHover ? SKYBLUE : DARKGRAY
    );

    const char* levelsText = "LEVELS";
    int levelsWidth = MeasureText(levelsText, 24);

    DrawText(
        levelsText,
        700 - levelsWidth / 2,
        427,
        24,
        WHITE
    );


    // MAIN MENU button
    DrawRectangleRec(
        mainMenuButton,
        mainMenuHover ? hoverColor : normalColor
    );

    DrawRectangleLinesEx(
        mainMenuButton, 2,
        mainMenuHover ? SKYBLUE : DARKGRAY
    );

    const char* menuText = "MAIN MENU";
    int menuWidth = MeasureText(menuText, 24);

    DrawText(
        menuText,
        700 - menuWidth / 2,
        517,
        24,
        WHITE
    );


    // Handle button clicks
    if (mouseClicked)
    {
        if (resumeHover)
        {
            return MENU_RESUME;
        }

        if (levelsHover)
        {
            return MENU_OPEN_LEVELS;
        }

        if (mainMenuHover)
        {
            return MENU_MAIN_MENU;
        }
    }

    return MENU_NONE;
}



MenuAction Menu::DrawLevelSelect(
    Vector2 mousePosition,
    bool mouseClicked,
    int &selectedLevel)
{
    // Screen title
    const char* title = "SELECT LEVEL";

    int titleWidth = MeasureText(title, 45);

    DrawText(
        title,
        (1400 - titleWidth) / 2,
        150,
        45,
        SKYBLUE
    );

    const char* subtitle = "CHOOSE YOUR NEXT MISSION";

    int subtitleWidth = MeasureText(subtitle, 18);

    DrawText(
        subtitle,
        (1400 - subtitleWidth) / 2,
        215,
        18,
        LIGHTGRAY
    );


    // Level card dimensions
    float cardWidth = 230;
    float cardHeight = 190;

    float cardY = 300;

    // Level card positions
    Rectangle level1 = {
        320, cardY, cardWidth, cardHeight
    };

    Rectangle level2 = {
        585, cardY, cardWidth, cardHeight
    };

    Rectangle level3 = {
        850, cardY, cardWidth, cardHeight
    };


    // Check mouse hovering
    bool hover1 = CheckCollisionPointRec(
        mousePosition, level1
    );

    bool hover2 = CheckCollisionPointRec(
        mousePosition, level2
    );

    bool hover3 = CheckCollisionPointRec(
        mousePosition, level3
    );


    Color normalColor = {15, 30, 48, 255};
    Color hoverColor = {25, 75, 105, 255};


    // -------------------------
    // LEVEL 1
    // -------------------------

    DrawRectangleRec(
        level1,
        hover1 ? hoverColor : normalColor
    );

    DrawRectangleLinesEx(
        level1, 2,
        hover1 ? SKYBLUE : DARKGRAY
    );

    DrawText("LEVEL 01", 380, 335, 27, SKYBLUE);

    DrawText("THE BEGINNING", 365, 390, 19, WHITE);

    DrawText("Learn to navigate", 365, 435, 16, LIGHTGRAY);


    // -------------------------
    // LEVEL 2
    // -------------------------

    DrawRectangleRec(
        level2,
        hover2 ? hoverColor : normalColor
    );

    DrawRectangleLinesEx(
        level2, 2,
        hover2 ? SKYBLUE : DARKGRAY
    );

    DrawText("LEVEL 02", 645, 335, 27, SKYBLUE);

    DrawText("GRAVITY TRAP", 630, 390, 19, WHITE);

    DrawText("Stronger gravity", 630, 435, 16, LIGHTGRAY);


    // -------------------------
    // LEVEL 3
    // -------------------------

    DrawRectangleRec(
        level3,
        hover3 ? hoverColor : normalColor
    );

    DrawRectangleLinesEx(
        level3, 2,
        hover3 ? SKYBLUE : DARKGRAY
    );

    DrawText("LEVEL 03", 910, 335, 27, SKYBLUE);

    DrawText("SURVIVAL", 910, 390, 19, WHITE);

    DrawText("More hazards", 910, 435, 16, LIGHTGRAY);


    // -------------------------
    // BACK BUTTON
    // -------------------------

    Rectangle backButton = {
        590, 570, 220, 55
    };

    bool backHover = CheckCollisionPointRec(
        mousePosition, backButton
    );

    DrawRectangleRec(
        backButton,
        backHover ? hoverColor : normalColor
    );

    DrawRectangleLinesEx(
        backButton, 2,
        backHover ? SKYBLUE : DARKGRAY
    );

    const char* backText = "BACK";

    int backWidth = MeasureText(backText, 20);

    DrawText(
        backText,
        700 - backWidth / 2,
        587,
        20,
        WHITE
    );


    // -------------------------
    // HANDLE BUTTON CLICKS
    // -------------------------

    if (mouseClicked)
    {
        if (hover1)
        {
            selectedLevel = 1;
            return MENU_SELECT_LEVEL;
        }

        if (hover2)
        {
            selectedLevel = 2;
            return MENU_SELECT_LEVEL;
        }

        if (hover3)
        {
            selectedLevel = 3;
            return MENU_SELECT_LEVEL;
        }

        if (backHover)
        {
            return MENU_BACK;
        }
    }

    return MENU_NONE;
}
