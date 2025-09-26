#include "/home/daniil/Tetris Castle/include/PathToProgaramms.h"

// УДАЛИТЕ ЭТИ СТРОКИ - они конфликтуют с параметрами функций
// GameTextures textures;
// IsometricMap map;
// Tile tyle;

void BuildMechanic::DrawGhostSprite(Texture2D textures, Vector2 position)
{
    // tyle.position = {0,0,0}; // УДАЛИТЕ ЭТУ СТРОКУ
    if(Button::IsBuildModeActive())
    {
        DrawTexturePro(textures,Rectangle {0, 0, 32, 32}, 
        Rectangle {position.x-15, position.y-15, 50,50}, Vector2 {0,0}, 
        float(0), Color {255,255,255,140});
    }
}

void BuildMechanic::Build(IsometricMap& map, Vector2 screenPos, Texture2D texture, Camera2D camera)
{
    if (!Button::IsBuildModeActive()) return;
    
    // Преобразуем экранные координаты мыши в мировые координаты с учетом камеры
    Vector2 worldPos = GetScreenToWorld2D(screenPos, camera);
    
    // Получаем тайл под курсором (используем мировые координаты)
    Tile* tile = GetTileAtScreenPos(map, worldPos);
    
    if (tile) 
    {
        // Визуальная обратная связь - подсветка доступных тайлов
        Vector2 tileScreenPos = IsometricToScreen(tile->position, map.origin);
        
        if (tile->walkable && !tile->hasBuilding) 
        {
            // Подсветка зеленым - можно строить
            DrawRectangleLinesEx(
                Rectangle{tileScreenPos.x - TILE_SIZE/2, tileScreenPos.y - TILE_SIZE/2, TILE_SIZE, TILE_SIZE},
                2.0f, GREEN
            );
            
            if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) 
            {
                tile->hasBuilding = true;
                std::cout << "Building placed at: " << tile->position.x << ", " << tile->position.z 
                         << " | Screen pos: " << screenPos.x << ", " << screenPos.y
                         << " | World pos: " << worldPos.x << ", " << worldPos.y << std::endl;
            }
        }
        else 
        {
            // Подсветка красным - нельзя строить
            DrawRectangleLinesEx(
                Rectangle{tileScreenPos.x - TILE_SIZE/2, tileScreenPos.y - TILE_SIZE/2, TILE_SIZE, TILE_SIZE},
                2.0f, RED
            );
        }
    }
    else
    {
        std::cout << "No tile found at screen pos: " << screenPos.x << ", " << screenPos.y 
                 << " | World pos: " << worldPos.x << ", " << worldPos.y << std::endl;
    }
}

void BuildMechanic::DrawBuildPreview(IsometricMap& map, Vector2 screenPos, Texture2D texture, Camera2D camera)
{
    if (!Button::IsBuildModeActive()) return;
    
    // Преобразуем экранные координаты мыши в мировые координаты с учетом камеры
    Vector2 worldPos = GetScreenToWorld2D(screenPos, camera);
    
    // Получаем тайл под курсором
    Tile* tile = GetTileAtScreenPos(map, worldPos);
    
    if (tile && tile->walkable && !tile->hasBuilding) 
    {
        Vector2 tileScreenPos = IsometricToScreen(tile->position, map.origin);
        
        // Рисуем полупрозрачную текстуру постройки
        Rectangle sourceRec = {0, 0, float(texture.width), float(texture.height)};
        Rectangle destRec = {
            tileScreenPos.x - TILE_SIZE/2, 
            tileScreenPos.y - TILE_SIZE/2 - (tile->height + 1) * (TILE_SIZE / 4),
            TILE_SIZE, 
            TILE_SIZE
        };
        Vector2 origin = {TILE_SIZE/2, TILE_SIZE/2};
        
        DrawTexturePro(texture, sourceRec, destRec, origin, 0.0f, Fade(WHITE, 0.7f));
    }
}