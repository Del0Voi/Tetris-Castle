#pragma once

#include "raylib.h"

// Задаем структуру с текстурами поверхностями
typedef struct {
    Texture2D grass;
    Texture2D water;
    Texture2D mountain;
    Texture2D forest;
    Texture2D sand;
    Texture2D house;
} GameTextures;

// Объявляем метод LoadTextures с типом возврщаемым значений структурой GameTextures
GameTextures LoadTextures(void);
GameTextures GetTextureByNoiseValue(float noiseValue, GameTextures textures);
void UnloadTextures(GameTextures textures);