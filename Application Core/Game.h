#pragma once
#ifndef GAME_H
#define GAME_H
#include "raylib.h"
#include "/home/daniil/Tetris Castle/Gameplay File Setting/IsometricMap.h"
#include "/home/daniil/Tetris Castle/Resource Managers/TextureManager.h"
#include "/home/daniil/Tetris Castle/Data & Configuration/GameSetting.h"
#include "/home/daniil/Tetris Castle/Data & Configuration/SettingManager.h"
#include "/home/daniil/Tetris Castle/UI/ButtonUI.h"
#include <iostream>

class Game {
public:
    Game();
    ~Game();
    void Run();
private:
    void ProcessInput();
    void Render();
    void DrawUI();

    IsometricMap map;
    GameTextures textures;
    Camera2D camera;
    Tile* selectedTile;
};
#endif