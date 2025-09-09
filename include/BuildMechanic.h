#pragma once

#include "/home/daniil/Tetris Castle/include/PathToProgaramms.h"

#include "raylib.h"
#include <vector>
#include <string>
#include <iostream>

struct BuildParametrs
{
    Rectangle PosTexture; // ВЫБОР ЭЛЕМЕНТА ТЕКСТУРЫ ИЗ 4-Х ЗНАЧЕНИЙ
    Vector2 position; //ВЕКТОР ДЛЯ СИНХРОНИЗАЦИИ С МЫШЬЮ
    Rectangle PosDest; //ПОЗИЦИЯ ТЕКСТУРЫ ИЗ 4 ЗНАЧЕНИЙБ КУДА ВХОДИТ ВЕКТОР
    Vector2 origin; //ПОЗИЦИЯ ПОВОРОТА И МАСШТАБИРОВАНИЯ
    float revers;

};

class BuildMechanic
{
    BuildParametrs buildparametrs;
    bool mousebuild;
    
    public:
        static void DrawGhostSprite(Texture2D textures, Vector2 ballposition);
        bool IsPlayerOnTile(Vector2 playerScreenPos, Vector2 tileIsoPos, float tileWidth, float tileHeight);
};