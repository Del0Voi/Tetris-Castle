#include "Game.h"
#include "raymath.h"
#include <stdlib.h>
#include <math.h>
Button* startButton;
Game::Game()
{
    GameData::gameSettings.CreateJsonFile("data.json");
    GameData::gameSettings.LoadFromJson("data.json");

    ScreenSetting screen = GameData::synchronizationData();

    InitWindow(screen.ScreenWidth, screen.ScreenHeight, "Tetris Castle");


    SetTargetFPS(60);

    textures = LoadTextures();
    map = CreateMap(25, 25);  // Используйте MAP_WIDTH/MAP_HEIGHT
    GenerateTerrain(&map);

    camera = {0};
    camera.target = (Vector2){0, 0};
    camera.offset = (Vector2){screen.ScreenWidth/2.0f, screen.ScreenHeight/2.0f};
    camera.rotation = 0.0f;
    camera.zoom = 1.0f;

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

void Game::ProcessInput()
{
    Vector2 mousePos = GetMousePosition();
    Vector2 worldMousePos = GetScreenToWorld2D(mousePos, camera);
    
    if (IsKeyDown(KEY_W)) camera.target.y -= 400 * GetFrameTime();
    if (IsKeyDown(KEY_S)) camera.target.y += 400 * GetFrameTime();
    if (IsKeyDown(KEY_A)) camera.target.x -= 400 * GetFrameTime();
    if (IsKeyDown(KEY_D)) camera.target.x += 400 * GetFrameTime();
    
    camera.zoom += GetMouseWheelMove() * 0.08f;
    camera.zoom = Clamp(camera.zoom, 0.7f, 2.5f);
    
    selectedTile = GetTileAtScreenPos(map, worldMousePos);
}

void Game::Render()
{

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

    DrawUI();
    EndDrawing();
}

void Game::Run()
{
    while (!WindowShouldClose())
    {
        float deltaTime = GetFrameTime();
        ProcessInput();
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