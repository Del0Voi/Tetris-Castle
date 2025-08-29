#pragma once
#include "raylib.h"
#include <vector>
#include <string>
#include <iostream>
#include "/home/daniil/Tetris Castle/Resource Managers/TextureManager.h"
#include "/home/daniil/Tetris Castle/Gameplay File Setting/IsometricMap.h"


class Button
{
    private:
        Rectangle bounds;
        float x;
        float y;
        float width;
        float height;
        Color color;
        bool isPressed;
        bool isHoverd;
    public:
        Button(float x, float y, float width, float height, Color color);
        bool isPressedButton();
        void ButtonDraw();
        void DrawHouse();
};
