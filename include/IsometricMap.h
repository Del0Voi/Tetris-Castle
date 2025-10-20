#pragma once

#include "raylib.h"
#include "/home/daniil/Tetris Castle/include/TextureManager.h"
#include "/home/daniil/Tetris Castle/include/tetrisMain.h"
#include <iostream>
#define MAP_WIDTH 25
#define MAP_HEIGHT 25
#define TILE_SIZE 32

typedef enum
{
    TILE_GRASS,
    TILE_FOREST,
    TILE_WATER,
    TILE_SEND,
    TILE_MOUNTAIN,
    TILE_HOME
}  TileType;

typedef struct
{
    TileType type;
    int height;
    bool walkable;
    Vector3 position;
    bool hasBuilding = false;
    Texture2D buildingTexture;
} Tile;

typedef struct
{
    int width;
    int height;
    Tile** tiles;
    Vector2 origin;
} IsometricMap;

Vector2 IsometricToScreen(Vector3 worldPos, Vector2 origin);
Vector3 ScreenToIsometric(Vector2 screenPos, Vector2 origin);
IsometricMap CreateMap(int width, int height);
void GenerateTerrain(IsometricMap* map);
void DrawTexturedTile(Vector2 center, Texture2D texture, int height, bool highlight);
void DrawIsometricMap(IsometricMap map, GameTextures textures);
Tile* GetTileAtScreenPos(IsometricMap map, Vector2 screenPos);
Rectangle GetCameraViewArea(Camera2D camera);
void DrawVisibleTiles(IsometricMap map, Camera2D camera, GameTextures textures);
void Zoom();