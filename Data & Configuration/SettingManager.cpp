#include "SettingManager.h"
#include "GameSetting.h"
using namespace::std;
using json = nlohmann::json;


json JsonManager::CreateDataJson()
{
    /*Создаем данные для JSON*/
    json game_data;

    game_data["game"] = "Tetris Castle";
    game_data["version"] = "1.0.0";
    game_data["setting"]["screen"]["width"] = 800;
    game_data["setting"]["screen"]["height"] = 600;
    game_data["setting"]["fullscreen"] = true;

    CurrentData = game_data;
    /*Передаем данные из локальной переменной метода в локальную переменную класса, чтобы
    данными могли пользоваться другие методы класса */
    return game_data;
}

void JsonManager::CreateJsonFile(const std::string& filename)
{
    json game_data = CreateDataJson();
    /*Создаем файл JSON если его нет (.is_null())*/

    if(CurrentData.is_null())
    {
        CreateDataJson();
        std::cout << "File created" << endl;
    }

    SaveToJson(CurrentData,filename);
}

void JsonManager::LoadFromJson(const std::string& filename)
{
    /*Загружаем данные из JSON файла в оперативнуюп память программы*/
    try
    {
        std::ifstream file(filename);
        if (file.is_open())
        {
            file >> CurrentData;
            std::cout << "Data is alredy downloads from " << filename << std::endl;

        } else
        {
            std::cout << "File " << filename << " don't find. Create new file." << std::endl;
            CreateDataJson();
            SaveToJson(CurrentData,filename);
        }
    }
    catch(const std::exception& e)
    {
        std::cerr << "Json file downloads error" << e.what() << '\n';
        CurrentData = json::object();
    }
}

void JsonManager::SaveToJson(const json& data, const std::string& filename)
{
    /*При закрытии программы сохраняем измененные данные в JSON*/
    try
    {
        std::ofstream file(filename);
        if (file.is_open())
        {
            file << data.dump(4);
            std::cout << "Data sucessfulle saved in " << filename << std::endl;
        } else
        {
            std::cerr << "File don't open for saving" << filename << std::endl;
        }
    }
    catch(const std::exception& e)
    {
        std::cerr << "Json file rorror to save" << e.what() << '\n';
    }
}


/* Все ниже перечисленные Get & Set нужны для передачи из Json в оперативнку, вместе с проверкой*/
int JsonManager::GetInt(const std::string& key, int defaultValue)
{
    return CurrentData.value(key, defaultValue); //получить ключ - значение
}

bool JsonManager::GetBool(const std::string& key, bool defaultValue)
{
    return CurrentData.value(key, defaultValue); //получить ключ - значение
}

char JsonManager::GetString(const std::string& key, bool defaultValue)
{
    return CurrentData.value(key, defaultValue); //получить ключ - значение
}


void JsonManager::SetInt(const std::string& key, int value)
{
    CurrentData[key] = value;
}

void JsonManager::SetBool(const std::string& key, bool value)
{
    CurrentData[key] = value;
}

void JsonManager::SetString(const std::string& key, bool value)
{
    CurrentData[key] = value;
}