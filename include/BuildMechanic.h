#pragma once

#include "/home/daniil/Tetris Castle/include/IsometricMap.h"
#include "/home/daniil/Tetris Castle/include/tetrisMain.h"
#include "/home/daniil/Tetris Castle/include/ButtonUI.h"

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
        void Build(IsometricMap& map, Vector2 screenPos, Texture2D texture, Camera2D camera, Tetris& tetris);
        void DrawBuildPreview(IsometricMap& map, Vector2 screenPos, Texture2D texture, Camera2D camera);
};