#include "/home/daniil/Tetris Castle/include/tetrisMain.h"
#include "/home/daniil/Tetris Castle/include/IsometricMap.h"
#include "/home/daniil/Tetris Castle/include/GameSetting.h"
#include <random>
#include <chrono>

void Tetris::StartTetris()
{
    if(!TileIsBuild) return;

    DrawGUI();
    MoveControlBlock();
    BlockMovement();
}

void Tetris::TetrisLoop()
{

}

void Tetris::DrawGUI()
{
    DrawRectangle(GRID_OFFSET_X, GRID_OFFSET_Y, 
                  GRID_WIDTH * CELL_SIZE, 
                  GRID_HEIGHT * CELL_SIZE, 
                  DARKGRAY);

    // Рисуем вертикальные линии сетки
    for (int x = 0; x <= GRID_WIDTH; x++)
    {
        int lineX = GRID_OFFSET_X + x * CELL_SIZE;
        DrawLine(lineX, GRID_OFFSET_Y, 
                 lineX, GRID_OFFSET_Y + GRID_HEIGHT * CELL_SIZE, 
                 LIGHTGRAY);
    }

    // Рисуем горизонтальные линии сетки
    for (int y = 0; y <= GRID_HEIGHT; y++)
    {
        int lineY = GRID_OFFSET_Y + y * CELL_SIZE;
        DrawLine(GRID_OFFSET_X, lineY,
                 GRID_OFFSET_X + GRID_WIDTH * CELL_SIZE, lineY,
                 LIGHTGRAY);
    }

    // Рисуем границу игрового поля
    DrawRectangleLines(GRID_OFFSET_X, GRID_OFFSET_Y,
                       GRID_WIDTH * CELL_SIZE,
                       GRID_HEIGHT * CELL_SIZE,
                       WHITE);
}

void Tetris::DrawBlock(int gridX, int gridY, Color color)
{
    // Рисуем блок в указанной позиции сетки
    int screenX = GRID_OFFSET_X + gridX * CELL_SIZE;
    int screenY = GRID_OFFSET_Y + gridY * CELL_SIZE;
    
    DrawRectangle(screenX, screenY, CELL_SIZE, CELL_SIZE, color);
    DrawRectangleLines(screenX, screenY, CELL_SIZE, CELL_SIZE, BLACK);
}

void Tetris::BlockMovement()
{
    int animationSpeed = 1;
    float deltaTime = GetFrameTime();

    // Обновляем позицию (используем float для плавного движения)
    currentBlockY += animationSpeed * deltaTime;

    // Отрисовка блока (приводим к int для отрисовки в сетке)
    DrawBlock((int)currentBlockX, (int)currentBlockY, BLUE);
    
    // Сброс позиции, когда блок выходит за пределы экрана
    if (currentBlockY >= GRID_HEIGHT) {
        currentBlockY = 4.0f;
    }
}

void Tetris::MoveControlBlock()
{
    ControlInput controlinput = GameData::GetControlData();
    int moveSpeed = 1; // Скорость движения

    if (IsKeyDown(controlinput.MoveForward)) 
        currentBlockY -= moveSpeed; // Исправлено: -= вместо -
    if (IsKeyDown(controlinput.MoveBack)) 
        currentBlockY += moveSpeed; // Исправлено: += вместо +
    if (IsKeyDown(controlinput.MoveLeft)) 
        currentBlockX -= moveSpeed; // Исправлено: -= вместо -
    if (IsKeyDown(controlinput.MoveRight)) 
        currentBlockX += moveSpeed; // Исправлено: += вместо +

    // Ограничение движения в пределах сетки
    if (currentBlockX < 0) currentBlockX = 0;
    if (currentBlockX >= GRID_WIDTH) currentBlockX = GRID_WIDTH - 1;
    if (currentBlockY < 0) currentBlockY = 0;
    if (currentBlockY >= GRID_HEIGHT) currentBlockY = GRID_HEIGHT - 1;
}

