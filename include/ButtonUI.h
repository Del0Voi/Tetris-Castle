#pragma once

#include "/home/daniil/Tetris Castle/include/PathToProgaramms.h"

#include "raylib.h"
#include <vector>
#include <string>
#include <iostream>

struct ButtonSetting
{
    Rectangle bounds;
    Color color;
    bool isPressed;
    bool isHoverd;
};

class Button
{
    static ButtonSetting buttonsetting;
    static bool buildModeActive;

    public:

        Rectangle iconPositions;
        static ButtonSetting ButtonData();
        static void ButtonDraw();
        bool isPressedButton();
        static bool IsBuildModeActive();
        void SlidinkPanel(Texture2D texture);
        static void SetBuildModeActive(bool active);
};
