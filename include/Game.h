#pragma once
#ifndef GAME_H
#define GAME_H

#include "/home/daniil/Tetris Castle/include/PathToProgaramms.h"

#include "raylib.h"
#include <iostream>
#include "raymath.h"
#include <stdlib.h>
#include <math.h>

class Game {
public:
    Game();
    ~Game();
    void Run();
    void RenderMapMode();
    void RenderTetrisMode();
    void SwitchToTetrisMode();
    void SwitchToMapMode();
private:
    void Render();
    void DrawUI();


    IsometricMap map;
    GameTextures textures;
    Camera2D camera;
    Tile* selectedTile;
};
#endif