#include "ButtonUI.h"
// DrawRectangle(100, 100, 200, 200, BLUE);
Button::Button(float x, float y, float width, float height, Color color)
    : x(x), y(y), width(width), height(height), color(color)
{
    // Инициализация завершена в списке инициализации
    bounds = {x, y, width, height}; // Добавьте эту строку
    isPressed = false;
    isHoverd = false;

}

void Button::ButtonDraw()
{
    DrawRectangleRec(bounds, color);
    DrawRectangleLinesEx(bounds, 2, BLACK);
}

bool Button::isPressedButton()
{
    GameTextures textures;
    Tile tile;

    Vector2 mosuePos = GetMousePosition();
    bool mousePressed = IsMouseButtonPressed(MOUSE_LEFT_BUTTON);
    isHoverd = CheckCollisionPointRec(mosuePos, bounds);

    if (isHoverd && mousePressed)
    {
        isPressed = true;
        std::cout << "1" << std::endl;

    
        return true;
    }
    isPressed = false;
    return false;
}