#pragma once
#include "/home/daniil/Tetris Castle/include/JsonManager.h"
#include <vector>
#include <string>
#include <iostream>

/*
**************************************************
КЛАСС ДЛЯ ВНУТРЕННИХ(ОПЕРАТИВНЫХ)ЗНАЧЕНИЙ УПРАВЛЕНИЕ
И ДРУГО НАСТРОЕЧНОЙ ИНФОРМАЦИИ ИЗ JSON ФАЙЛА
**************************************************
*/

struct ScreenSetting
{
    /* Создаем структуру с данными об экране, которые потом будут сравниваться с JSON*/
    int ScreenWidth;
    int ScreenHeight;
    bool fullscreen;

};

struct ControlInput
{
    int MoveLeft;
    int MoveRight;
    int MoveBack;
    int MoveForward;
};

class GameData
{
    public:
    static ScreenSetting GetScreenData(); //Метод для синхранизации данных с джисон
    static ControlInput GetControlData(); //Метод для синхранизации данных с джисон
    static JsonManager gameSettings;   //доступ для JSonMAnager
    Camera2D camera;
    static void GetCameraData(Camera2D& camera);
};