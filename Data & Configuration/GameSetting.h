#pragma once
#include "SettingManager.h"
#include <vector>
#include <string>
#include <iostream>

struct ScreenSetting
{
    /* Создаем структуру с данными об экране, которые потом будут сравниваться с JSON*/
    int ScreenWidth;
    int ScreenHeight;
    bool fullscreen;

};

class GameData
{
    public:
    static ScreenSetting synchronizationData(); //Метод для синхранизации данных с джисон
    static JsonManager gameSettings;   //доступ для JSonMAnager
};