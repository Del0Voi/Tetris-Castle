#include "/home/daniil/Tetris Castle/include/PathToProgaramms.h"

GameTextures textures;
IsometricMap map;
Tile tyle;


void BuildMechanic::DrawGhostSprite(Texture2D textures, Vector2 position)
{
    tyle.position = {0,0,0};
    if(Button::IsBuildModeActive())
    {
        DrawTexturePro(textures,Rectangle {0, 0, 32, 32}, 
        Rectangle {position.x, position.y, 50,50}, Vector2 {0,0}, 
        float(0), Color {255,255,255,140});
    }
}

bool BuildMechanic::IsPlayerOnTile(Vector2 playerScreenPos, Vector2 tileIsoPos, float tileWidth, float tileHeight) {
    // Преобразуем изометрическую позицию тайла в экранные координаты
    // Правильное преобразование изометрических координат в экранные
    Vector2 origin = {0, 0}; // Используем стандартное начало координат
    Vector3 tileWorldPos = {tileIsoPos.x, 0.0f, tileIsoPos.y}; // Преобразуем в 3D координаты
    Vector2 tileScreenPos = IsometricToScreen(tileWorldPos, origin);
    
    float tolerance = 15.0f; // Увеличиваем допуск для лучшего попадания
    
    // Проверяем расстояние между позицией игрока и тайла
    float distance = Vector2Distance(playerScreenPos, tileScreenPos);
    
    return distance <= tolerance;
}