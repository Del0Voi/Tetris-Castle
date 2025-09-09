#include "/home/daniil/Tetris Castle/include/Game.h"

/*ОБЪЯВЛЯЕМ СТРУКТУРЫ И ПЕРЕДАЕМ ИМ ДАННЫЕ ИЗ КЛАССОВ*/
ScreenSetting screen = GameData::GetScreenData();
ControlInput controlinput = GameData::GetControlData();

/*ОБЪЯВЛЯЕМ КЛАСС ДЛЯ ДАЛЬНЕЙШЕГО ИСПОЛЬЗОВАНИЯ
БЕЗ ТАКОГО ОБЪЯВЛЕНИЯ */
Button button;
BuildMechanic buildmechanic;

Vector2 ballposition = {0,0};

Game::Game()
{
//    GameData::gameSettings.CreateJsonFile("data.json");
//    GameData::gameSettings.LoadFromJson("data.json");

    InitWindow(screen.ScreenWidth, screen.ScreenHeight, "Tetris Castle");
    SetTargetFPS(60);

    textures = LoadTextures();
    map = CreateMap(25, 25);  
    GenerateTerrain(&map);

    GameData::GetCameraData(camera);
    Button::ButtonData();

    selectedTile = NULL;
}

Game::~Game()
{
    // Освобождаем память карты
    for (int z = 0; z < map.height; z++) {
        free(map.tiles[z]);
    }
    free(map.tiles);
    
    UnloadTextures(textures);
    CloseWindow();
}

void Game::Render()
{
    ballposition = GetMousePosition();

    BeginDrawing();
    ClearBackground((Color){40, 45, 60, 255});

    BeginMode2D(camera);
        DrawVisibleTiles(map, camera, textures);

        if (selectedTile)
        {

            Vector2 screenPos = IsometricToScreen(selectedTile->position, map.origin);
            DrawTexturedTile(screenPos, textures.grass, selectedTile->height, true);

            // Vector2 tileIsoPos = {selectedTile->position.x, selectedTile->position.z};
            // if (buildmechanic.IsPlayerOnTile(ballposition, tileIsoPos, TILE_SIZE, TILE_SIZE/2)) {
            //     DrawText("ON TILE!", screenPos.x, screenPos.y - 30, 20, GREEN);
            // }

        }
    EndMode2D();

    BuildMechanic::DrawGhostSprite(textures.house, ballposition);
    Button::ButtonDraw();
    DrawUI();
    EndDrawing();
}

void Game::Run()
{
    ballposition = GetMousePosition();
    while (!WindowShouldClose())
    {
        float deltaTime = GetFrameTime();
        ControlSetting::MoveControl(camera);      // Вызов статических методов
        ControlSetting::CameraControl(camera, map, selectedTile);
        button.isPressedButton();
        Vector2 CurrentTile = {1,1};
        // Vector2 tileIsoPos = {selectedTile->position.x, selectedTile->position.z};
        // if (buildmechanic.IsPlayerOnTile(ballposition, tileIsoPos, TILE_SIZE, TILE_SIZE/2)) {
        //     DrawText("ON TILE!", (int)selectedTile->position.x,(int)selectedTile->position.y - 30, 20, GREEN);
        // }

        Render();
    }
}

void Game::DrawUI()
{
    DrawRectangle(0, 0, 1280, 35, Fade(BLACK, 0.8f));
    DrawText("Isometric Strategy - Right click to move | WASD: Camera | Mouse wheel: Zoom", 10, 8, 20, WHITE);
    
    if (selectedTile)
    {
        const char* tileName = "";
        switch (selectedTile->type) {
            case TILE_GRASS: tileName = "Grass"; break;
            case TILE_WATER: tileName = "Water"; break;
            case TILE_MOUNTAIN: tileName = "Mountain"; break;
            case TILE_FOREST: tileName = "Forest"; break;
            case TILE_SEND: tileName = "Sand"; break;
        }
        
        DrawText(TextFormat("Tile: %s | Position: %d,%d | Height: %d | Walkable: %s", 
                 tileName, (int)selectedTile->position.x, (int)selectedTile->position.z, 
                 selectedTile->height, selectedTile->walkable ? "Yes" : "No"), 
                 10, 45, 18, WHITE);
    }
    
    DrawText(TextFormat("FPS: %d", GetFPS()), 1180, 10, 20, GREEN);
}