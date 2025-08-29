#include "GameSetting.h"

JsonManager GameData::gameSettings; 

ScreenSetting GameData::synchronizationData()
{
    ScreenSetting screensetting;
    /*Передаем данные из JSON файла в оперативную память приложения*/
    screensetting.ScreenWidth = gameSettings.GetInt("setting.screen.width", 800);
    screensetting.ScreenHeight = gameSettings.GetInt("setting.screen.height", 600);
    screensetting.fullscreen = gameSettings.GetBool("setting.fullscreen", false);


    return screensetting; //возвращаемэти данные
}