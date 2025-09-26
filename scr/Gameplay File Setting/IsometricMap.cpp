#include "/home/daniil/Tetris Castle/include/IsometricMap.h"
#include "raymath.h"
#include <stdlib.h>
#include <math.h>

//По двум формулам поворачиваем проекция к экрану
Vector2 IsometricToScreen(Vector3 worldPos, Vector2 origin)
{
    Vector2 screenPos;
    screenPos.x = origin.x + (worldPos.x - worldPos.z) * (TILE_SIZE / 2);
    screenPos.y = origin.y + (worldPos.x + worldPos.z) * (TILE_SIZE / 4) - worldPos.y * 8;
    return screenPos;
}
//Синхронизуем позицию экрана и проэкции
Vector3 ScreenToIsometric(Vector2 screenPos, Vector2 origin)
{
    Vector3 worldPos;
    screenPos.x -= origin.x;
    screenPos.y -= origin.y;
    
    worldPos.x = (screenPos.x / (TILE_SIZE / 2) + screenPos.y / (TILE_SIZE / 4)) / 2.0f;
    worldPos.z = (screenPos.y / (TILE_SIZE / 4) - screenPos.x / (TILE_SIZE / 2)) / 2.0f;
    worldPos.y = 0;
    
    return worldPos;
}

//Генерируем карту
IsometricMap CreateMap(int width, int height)
{
    IsometricMap map;
    map.width = width;
    map.height = height;
    map.origin = (Vector2){0, 0};

    // Выделяется память для массива указателей на строки тайлов. Количество строк = высоте карты.
    map.tiles = (Tile**)malloc(height * sizeof(Tile*)); 
    for (int z = 0; z < height; z++)
    {
        map.tiles[z] = (Tile*)malloc(width * sizeof(Tile));
        for (int x = 0; x < width; x++)
        {
            map.tiles[z][x] = (Tile){
                .type = TILE_GRASS, //тип тайтла - трава TILE_GRASS
                .height = 0, //высота 0
                .walkable = true, // можно ходить - да
                .position = (Vector3){float(x), 0.0f, float(z)} //позиция относительно сгенерированного мира
                //Y = 0, так как высота = 0 за которую здсь отвечат Y
            };
        }
    }
    return map;
}

//Генерируем разноообразный террей(локации)
void GenerateTerrain(IsometricMap* map)
{
    for (int z = 0; z < map->height; z++)
    {
        for (int x = 0; x < map->width; x++)
        {
            float noise = 1;//(float)(rand() % 100) / 100.0f; //Генерируем случайное значени шума, чтобы
            //сгенерировать новый террейн

            if (noise < 0.08f)
            {
                map->tiles[z][x].type = TILE_MOUNTAIN; 
                //[z] и [x] генерируют расположение для текстур. В данный момент по их координатам
                // будет расположены гора
                map->tiles[z][x].height = 1 + rand() % 2;
                //выоста объекта по указанным координатам
                map->tiles[z][x].walkable = false;
                //по указанным координатам нельзя ходить
                //Остальные работают по такомуже принцепу, только они без высоты
            }
            else if (noise < 0.15f)
            {
                map->tiles[z][x].type = TILE_WATER;
                map->tiles[z][x].walkable = false;
            }
            else if (noise < 0.25f)
            {
                map->tiles[z][x].type = TILE_FOREST;
                map->tiles[z][x].walkable = true;
            }
            else if (noise < 0.35f)
            {
                map->tiles[z][x].type = TILE_SEND;
                map->tiles[z][x].walkable = true;
            }
        }
    }
    
/*  for (int x = 5; x < map->width - 5; x++)
    {
        map->tiles[10][x].type = TILE_SEND;
        map->tiles[x][10].type = TILE_SEND;
    } */
} 

void DrawTexturedTile(Vector2 center, Texture2D texture, int height, bool highlight)
{
    Rectangle sourceRec = {0, 0, float(texture.width), float(texture.height)}; // Получение текстур для рисование
    
    for (int i = 0; i <= height; i++) //Рисует нескоько блоков в высоту, чтобы придать ощущение высоты
    {
        Vector2 drawPos = {center.x, center.y - i * (TILE_SIZE / 4)}; //Каждый следующий блок рисуется выше предыдущего на TILE_SIZE/4 пикселей.
        Rectangle destRec = {drawPos.x, drawPos.y, TILE_SIZE, TILE_SIZE}; //Рисуем текстуру с центром в точке drawPos.
        Vector2 origin = {TILE_SIZE/2, TILE_SIZE/2};
        
        Color tint = WHITE;
        if (highlight) {
            tint = Fade(YELLOW, 0.3f); //Полупрозрачная желтая подстветка
        }
        else if (i > 0) {
            tint = GRAY; //вехние блоки серые
        }
        
        DrawTexturePro(texture, sourceRec, destRec, origin, 0.0f, tint);
    }
    
    if (highlight)
    {
        Vector2 topPos = {center.x, center.y - height * (TILE_SIZE / 4)};
        Rectangle outlineRec = {
            topPos.x - TILE_SIZE/2,
            topPos.y - TILE_SIZE/2,
            TILE_SIZE,
            TILE_SIZE
        };
        DrawRectangleLinesEx(outlineRec, 2.0f, YELLOW);
    }
}


void DrawIsometricMap(IsometricMap map, GameTextures textures)
{
    //Соединяем Текстуры и колизию
    for (int z = 0; z < map.height; z++)
    {
        for (int x = 0; x < map.width; x++)
        {
            Tile tile = map.tiles[z][x];
            Vector2 screenPos = IsometricToScreen(tile.position, map.origin);
            
            Texture2D texture;
            switch (tile.type) {
                case TILE_GRASS: texture = textures.grass; break;
                case TILE_WATER: texture = textures.water; break;
                case TILE_MOUNTAIN: texture = textures.mountain; break;
                case TILE_FOREST: texture = textures.forest; break;
                case TILE_SEND: texture = textures.sand; break;
                default: texture = textures.grass;
            }
            
            DrawTexturedTile(screenPos, texture, tile.height, false);
        }
    }
}

Tile* GetTileAtScreenPos(IsometricMap map, Vector2 screenPos)
{
    Vector3 worldPos = ScreenToIsometric(screenPos, map.origin);
    int x = (int)floorf(worldPos.x + 0.5f);
    int z = (int)floorf(worldPos.z + 0.5f);
    
    if (x >= 0 && x < map.width && z >= 0 && z < map.height)
    {
        return &map.tiles[z][x];
    }
    return NULL;
}

Rectangle GetCameraViewArea(Camera2D camera)
{
    Rectangle area;
    area.x = camera.target.x - GetScreenWidth() / (2 * camera.zoom);
    area.y = camera.target.y - GetScreenHeight() / (2 * camera.zoom);
    area.width = GetScreenWidth() / camera.zoom;
    area.height = GetScreenHeight() / camera.zoom;
    return area;
}

void DrawVisibleTiles(IsometricMap map, Camera2D camera, GameTextures textures)
{
    Rectangle viewArea = GetCameraViewArea(camera);
    viewArea.x -= TILE_SIZE * 2;
    viewArea.y -= TILE_SIZE * 2;
    viewArea.width += TILE_SIZE * 4;
    viewArea.height += TILE_SIZE * 4;
    
    for (int z = 0; z < map.height; z++)
    {
        for (int x = 0; x < map.width; x++)
        {
            Tile tile = map.tiles[z][x];
            Vector2 screenPos = IsometricToScreen(tile.position, map.origin);
            
            if (CheckCollisionPointRec(screenPos, viewArea))
            {
                Texture2D texture;
                switch (tile.type) {
                    case TILE_GRASS: texture = textures.grass; break;
                    case TILE_WATER: texture = textures.water; break;
                    case TILE_MOUNTAIN: texture = textures.mountain; break;
                    case TILE_FOREST: texture = textures.forest; break;
                    case TILE_SEND: texture = textures.sand; break;
                    default: texture = textures.grass;
                }
                
                DrawTexturedTile(screenPos, texture, tile.height, false);
            
                if (tile.hasBuilding) {
                    // Отрисовываем дом поверх тайла с небольшой высотой
                    Vector2 buildingPos = screenPos;
                    buildingPos.y -= (tile.height + 1) * (TILE_SIZE / 4); // Поднимаем дом выше
                    
                    Rectangle sourceRec = {0, 0, float(textures.house.width), float(textures.house.height)};
                    Rectangle destRec = {buildingPos.x, buildingPos.y-5, TILE_SIZE, TILE_SIZE};
                    Vector2 origin = {TILE_SIZE/2, TILE_SIZE/2};
                    
                    DrawTexturePro(textures.house, sourceRec, destRec, origin, 0.0f, WHITE);
                }
            }
        }
    }
}

Vector2 IsoToMap(Vector2 screenPos) {
    float halfW = TILE_SIZE / 2.0f;
    float halfH = TILE_SIZE / 4.0f;

    int x = (int)((screenPos.y / halfH + screenPos.x / halfW) / 2);
    int y = (int)((screenPos.y / halfH - screenPos.x / halfW) / 2);

    return { (float)x, (float)y };
}