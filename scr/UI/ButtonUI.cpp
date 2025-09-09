#include "/home/daniil/Tetris Castle/include/PathToProgaramms.h"

ButtonSetting Button::buttonsetting;

ButtonSetting Button::ButtonData()
{
    buttonsetting.bounds = {0,35,100,50};
    buttonsetting.color = BLUE;
    buttonsetting.isHoverd = false;
    buttonsetting.isPressed = false;

    return buttonsetting;
}

void Button::ButtonDraw()
{
    DrawRectangleRec(buttonsetting.bounds, buttonsetting.color);
    DrawRectangleLinesEx(buttonsetting.bounds, 2, BLACK);
}

bool Button::isPressedButton()
{
    Vector2 mousePos = GetMousePosition();
    bool mousePressed = IsMouseButtonPressed(MOUSE_LEFT_BUTTON);
    
    buttonsetting.isHoverd = CheckCollisionPointRec(mousePos, buttonsetting.bounds);
    
    if (buttonsetting.isHoverd && mousePressed)
    {
        buttonsetting.isPressed = !buttonsetting.isPressed; // Переключаем состояние
        std::cout << "Build mode: " << (buttonsetting.isPressed ? "ON" : "OFF") << std::endl;
        return true;
    }
    
    return false;
}


bool Button::IsBuildModeActive()
{
    return buttonsetting.isPressed;
}