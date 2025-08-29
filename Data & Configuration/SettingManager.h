#pragma once
#include "json.hpp"
#include <fstream> 
#include <iostream>
#include <string>

/*Файл для работы с JSON файлами, их перноами и хранением*/

using json = nlohmann::json;

class JsonManager
{
    public:
        json CreateDataJson();
        void CreateJsonFile(const std::string& filename = "data.json");
        void LoadFromJson(const std::string& filename = "data.json");
        void SaveToJson(const json& data, const std::string& filename = "data.json");
        // Получение значений
        int GetInt(const std::string& key, int defaultValue = 0);
        bool GetBool(const std::string& key, bool defaultValue = false);
        char GetString(const std::string& key, bool defaultValue = false);

        // Установка значений
        void SetInt(const std::string& key, int value);
        void SetBool(const std::string& key, bool value);
        void SetString(const std::string& key, bool defaultValue = false);

    private:
        json CurrentData;
    
};

