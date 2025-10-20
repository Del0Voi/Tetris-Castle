#include "/home/daniil/Tetris Castle/include/Game.h"

/*ОБЪЯВЛЯЕМ СТРУКТУРЫ И ПЕРЕДАЕМ ИМ ДАННЫЕ ИЗ КЛАССОВ*/
ScreenSetting screen = GameData::GetScreenData();
ControlInput controlinput = GameData::GetControlData();

/*ОБЪЯВЛЯЕМ КЛАСС ДЛЯ ДАЛЬНЕЙШЕГО ИСПОЛЬЗОВАНИЯ
БЕЗ ТАКОГО ОБЪЯВЛЕНИЯ */
ButtonSetting buttonsetting;
Button button;
BuildMechanic buildmechanic;
Tetris tetris;
Tile tile;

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
    tetris.TileIsBuild = false; 
    buttonsetting.isPressed = false;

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
            }

        EndMode2D();
    if(!tetris.TileIsBuild)
    {
        
        BeginMode2D(camera);
            buildmechanic.Build(map, GetMousePosition(), textures.house, camera, tetris);
        EndMode2D();
        buildmechanic.DrawGhostSprite(textures.house, ballposition);

        button.SlidinkPanel(textures.house);

    }
    if(tetris.TileIsBuild) // Режим тетриса активен
    {

        tetris.StartTetris();
        if(IsKeyDown(KEY_F))
        {
            tetris.TileIsBuild = false;
            Button::SetBuildModeActive(false);
        }
    }

    DrawUI();
    EndDrawing();
}

void Game::Run()
{
    ballposition = GetMousePosition();
    while (!WindowShouldClose())
    {
        float deltaTime = GetFrameTime();

        button.isPressedButton();

        Render();
    }
}

void Game::DrawUI()
{
    DrawRectangle(0, 0, 1280, 35, Fade(BLACK, 0.8f));
    DrawText("Isometric Strategy - Right click to move | WASD: Camera | Mouse wheel: Zoom", 10, 8, 20, WHITE);
    
    if (selectedTile && tetris.TileIsBuild == false)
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