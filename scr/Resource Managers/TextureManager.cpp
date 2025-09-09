#include "/home/daniil/Tetris Castle/include/PathToProgaramms.h"

GameTextures LoadTextures(void)
{
    //В методе ппрописываем какие текстуры программе нужно закрузить
    GameTextures textures; 
    // локальный "накопитель" в него закгружаються все тектуры
    //а пото возвращаються в Game
    textures.forest = LoadTexture("/home/daniil/Tetris Castle/scr/resources/tile_forest.png");
    textures.grass = LoadTexture("/home/daniil/Tetris Castle/scr/resources/tile_grass.png");
    textures.mountain = LoadTexture("/home/daniil/Tetris Castle/scr/resources/tile_mountain.png");
    textures.sand = LoadTexture("/home/daniil/Tetris Castle/scr/resources/tile_sand.png");
    textures.water = LoadTexture("/home/daniil/Tetris Castle/scr/resources/tile_water.png");
    textures.house = LoadTexture("/home/daniil/Tetris Castle/scr/resources/Isometric-Houses-1-flip.png");

    //Фильтрация текстр=ур для улучшения их качества
    SetTextureFilter(textures.grass, TEXTURE_FILTER_BILINEAR);
    SetTextureFilter(textures.water, TEXTURE_FILTER_BILINEAR);
    SetTextureFilter(textures.mountain, TEXTURE_FILTER_BILINEAR);
    SetTextureFilter(textures.forest, TEXTURE_FILTER_BILINEAR);
    SetTextureFilter(textures.sand, TEXTURE_FILTER_BILINEAR);

    return textures; //возвращаем ранее накопленый "накопитель"
}

/*GameTextures GetTextureByNoiseValue(float noiseValue, GameTextures textures)
{
    // Настройте эти значения под вашу карту noise
    if (noiseValue < 0.2f) return textures.water;      // Низкие значения - вода
    else if (noiseValue < 0.4f) return textures.sand;  // Пляж/песок
    else if (noiseValue < 0.6f) return textures.grass; // Равнины/трава
    else if (noiseValue < 0.8f) return textures.forest;// Лес
    else return textures.mountain;                     // Горы - высокие значения
}*/

void UnloadTextures(GameTextures textures)
{
    UnloadTexture(textures.grass);
    UnloadTexture(textures.forest);
    UnloadTexture(textures.sand);
    UnloadTexture(textures.mountain);
    UnloadTexture(textures.water);

    //При завершении работы программы текстуры необходимо выгрузить.
}