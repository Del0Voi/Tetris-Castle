#include "/home/daniil/Tetris Castle/include/PathToProgaramms.h"

JsonManager GameData::gameSettings; 
/*Передаем данные из JSON файла в оперативную память приложения*/
ScreenSetting GameData::GetScreenData()
{
    ScreenSetting screensetting;

    /*
    НАСТРОЙКИ ЭКРАНА
    */
    screensetting.ScreenWidth = 800;//gameSettings.GetInt("setting.screen.width", 800);
    screensetting.ScreenHeight = 600;//gameSettings.GetInt("setting.screen.height", 600);
    screensetting.fullscreen = false;//gameSettings.GetBool("setting.fullscreen", false);


    return screensetting; //возвращаемэти данные

}

ControlInput GameData::GetControlData()
{
    ControlInput controlinput;

        /*
    НАСТРОЙКИ КЛАВИШЬ УПРАВЛЕНИЯ ПЕРЕМЕЩЕНИЯ
    */
    controlinput.MoveBack = KEY_S;
    controlinput.MoveForward = KEY_W;
    controlinput.MoveLeft = KEY_A;
    controlinput.MoveRight = KEY_D;

    return controlinput;
}

void GameData::GetCameraData(Camera2D& camera)
{
    ScreenSetting screensetting = GetScreenData();

    camera = {0};
    camera.target = (Vector2){0, 0};
    camera.offset = (Vector2){screensetting.ScreenWidth/2.0f, screensetting.ScreenHeight/2.0f};
    camera.rotation = 0.0f;
    camera.zoom = 1.0f;
}