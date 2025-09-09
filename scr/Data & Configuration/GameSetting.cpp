#include "/home/daniil/Tetris Castle/include/GameSetting.h"

void ControlSetting::CameraControl(Camera2D& camera, IsometricMap& map, Tile*& selectedTile)
{
    Vector2 mousePos = GetMousePosition();
    Vector2 worldMousePos = GetScreenToWorld2D(mousePos, camera);

    camera.zoom += GetMouseWheelMove() * 0.08f;
    camera.zoom = Clamp(camera.zoom, 0.7f, 2.5f);
    
    selectedTile = GetTileAtScreenPos(map, worldMousePos);
}

void ControlSetting::MoveControl(Camera2D& camera)
{
    ControlInput controlinput = GameData::GetControlData();

    if (IsKeyDown(controlinput.MoveForward)) camera.target.y -= 400 * GetFrameTime();
    if (IsKeyDown(controlinput.MoveBack)) camera.target.y += 400 * GetFrameTime();
    if (IsKeyDown(controlinput.MoveLeft)) camera.target.x -= 400 * GetFrameTime();
    if (IsKeyDown(controlinput.MoveRight)) camera.target.x += 400 * GetFrameTime();
}