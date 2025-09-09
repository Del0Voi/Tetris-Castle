#pragma once
#include "raylib.h"
#include "/home/daniil/Tetris Castle/include/PathToProgaramms.h"
#include <vector>
#include <iostream>
#include "raymath.h"
#include <stdlib.h>
#include <math.h>

class ControlSetting
{
    public: 
        static void CameraControl(Camera2D& camera, IsometricMap& map, Tile*& selectedTile);
        static void MoveControl(Camera2D& camera);
        Camera2D camera;
        Tile* selectedTile;
        IsometricMap map;


};