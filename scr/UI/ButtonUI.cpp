#include "/home/daniil/Tetris Castle/include/PathToProgaramms.h"

ButtonSetting Button::buttonsetting;

ButtonSetting Button::ButtonData()
{
    // buttonsetting.bounds = {0,35,100,50};
    // // buttonsetting.bounds = {0,500,800,80};
    buttonsetting.color = BLUE;
    buttonsetting.isHoverd = false;
    buttonsetting.isPressed = false;

    return buttonsetting;
}

// void Button::ButtonDraw()
// {
//     DrawRectangleRec(buttonsetting.bounds, buttonsetting.color);
//     DrawRectangleLinesEx(buttonsetting.bounds, 2, BLACK);
// }

void Button::SlidinkPanel(Texture2D texture)
{

    Rectangle HitBoxPanel = {0,500,800,80};
    static float PanelY = 800;
    float animationSpeed = 5.0f;
    float deltaTime = GetFrameTime();

    float iconSize = 60;
    float margin = 20;
    float startX = 50;
    
    Vector2 MousePos = GetMousePosition();
    buttonsetting.isHoverd = CheckCollisionPointRec(MousePos, HitBoxPanel);
    
    float targetY = buttonsetting.isHoverd ? 500 : 800;
    float difference = targetY - PanelY;
    PanelY += difference * animationSpeed * deltaTime;

    // Отрисовка панели
    DrawRectangleRec({0, PanelY, 800, 100}, BLUE);
    
    // Иконка дома
    Rectangle houseDest = {startX, PanelY + 20, iconSize, iconSize};
    DrawTexturePro(texture, 
                  {0, 0, float(texture.width), float(texture.height)},
                  houseDest, {0, 0}, 0, WHITE);

    iconPositions = houseDest;

    // Можно добавить подписи или подсветку при наведении
    if (CheckCollisionPointRec(MousePos, houseDest)) {
        DrawRectangleLinesEx(houseDest, 2, YELLOW); // Подсветка при наведении
    }
}

bool Button::isPressedButton()
{
    Vector2 mousePos = GetMousePosition();
    bool mousePressed = IsMouseButtonPressed(MOUSE_LEFT_BUTTON);
    
    buttonsetting.isHoverd = CheckCollisionPointRec(mousePos, iconPositions);
    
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

