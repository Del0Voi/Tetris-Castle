/*
Файл с кодом "тетриса" будет полностью здесь

Необходимо запрограммировать: 
1. Открываение поля слева, после постановки здания
2. Поле (ячейки), в котором будут падать фигуры
3. Логику формирования фигур
4. Логику падения фигур
5. Логику управление фигур
6. Создать логику генерации ресурсов в фигуры
7. Создать счетчик ресурсов
8. Создать глабальный таймер
9. Создать логику ускарение фигур
10. Создать бонусы и помехи
11. Необходимо сделать переключения состояния. К примеру когда игра на паузе таймер не приостанаавливаеться.
*/
#pragma once
#include "raylib.h"
#include <vector>
#include <string>
#include <iostream>
#include <random>
#include <map>
#include "/home/daniil/Tetris Castle/include/IsometricMap.h"



class Position
{
public:
    Position(int raw, int column);
    int row;
    int column;
};

class Block
{
public:
    Block();
    void Draw();
    void Move(int rows, int colums);
    std::vector<Position> GetCellPositions();
    int id;
    std::map<int, std::vector<Position>> cells;

private:
    int cellSize;
    int rotationState;
    std::vector<Color> colors;
    int rowOffset;
    int columnOffset;

};

class Tetris 
{
    const int GRID_WIDTH = 10;    // Ширина в клетках
    const int GRID_HEIGHT = 20;   // Высота в клетках  
    const int CELL_SIZE = 30;     // Размер клетки в пикселях
    const int GRID_OFFSET_X = 0; // Отступ сетки от края по X
    const int GRID_OFFSET_Y = 0; // Отступ сетки от края по Y

    void TetrisLoop();
    void DrawGUI();
    void DrawBlock(int gridX, int gridY, Color color);
    void BlockMovement();
    void MoveControlBlock();
    public:

        bool TileIsBuild = false;
        void StartTetris();
        
        float currentBlockY = 4.0f;
        float currentBlockX = 4.0f;

};