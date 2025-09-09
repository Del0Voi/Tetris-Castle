#pragma once
#include "/home/daniil/Tetris Castle/json.hpp"
#include <fstream> 
#include <iostream>
#include <string>

/*Файл для работы с JSON файлами, их парсингом и хранением*/

using json = nlohmann::json;

class JsonManager
{
    public:
        json CreateDataJson();
        void CreateJsonFile(const std::string& filename = "datagame.json");
        void LoadFromJson(const std::string& filename = "datagame.json");
        void SaveToJson(const json& data, const std::string& filename = "datagame.json");
        // Получение значений
        int GetInt(const std::string& key, int defaultValue = 0);
        bool GetBool(const std::string& key, bool defaultValue = false);

        // Установка значений
        void SetInt(const std::string& key, int value);
        void SetBool(const std::string& key, bool value);

        void Save();

    private:
        json CurrentData;
        std::string currentFilename;
    
};

