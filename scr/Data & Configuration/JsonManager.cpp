#include "/home/daniil/Tetris Castle/include/PathToProgaramms.h"
using namespace::std;
using json = nlohmann::json;
string currentFilename;

json JsonManager::CreateDataJson()
{
    /*
    // Создаем массив доступных разрешений
    json available_resolutions = json::array();
    
    available_resolutions.push_back({
        {"id", "800x600@60"},
        {"width", 800},
        {"height", 600},
        {"hz", 60},
        {"recommended", true}
    });
    
    available_resolutions.push_back({
        {"id", "1280x720@60"},
        {"width", 1280},
        {"height", 720},
        {"hz", 60},
        {"recommended", false}
    });
    
    available_resolutions.push_back({
        {"id", "1366x768@60"},
        {"width", 1366},
        {"height", 768},
        {"hz", 60},
        {"recommended", false}
    });
    
    available_resolutions.push_back({
        {"id", "1600x900@60"},
        {"width", 1600},
        {"height", 900},
        {"hz", 60},
        {"recommended", false}
    });
    
    available_resolutions.push_back({
        {"id", "1920x1080@60"},
        {"width", 1920},
        {"height", 1080},
        {"hz", 60},
        {"recommended", false}
    });
    
    available_resolutions.push_back({
        {"id", "2560x1440@144"},
        {"width", 2560},
        {"height", 1440},
        {"hz", 144},
        {"recommended", false}
    });

    // Собираем полный JSON
    json game_data = {
        {"game", "Tetrithrone"},
        {"version", "1.0.0"},
        {"settings", {
            {"graphics", {
                {"display", {
                    {"resolution", {
                        {"selected", "800x600@60"},
                        {"available", available_resolutions}
                    }},
                    {"window_mode", "windowed"},
                    {"vsync", true},
                    {"fps_limit", 60}
                }}
            }},
            {"audio", {
                {"master_volume", 1.0},
                {"music_volume", 0.8},
                {"effects_volume", 1.0}
            }},
            {"controls", {
                {"keyboard", {
                    {"move_left", "A"},
                    {"move_right", "D"},
                    {"rotate", "W"},
                    {"drop", "S"}
                }}
            }}
        }}
    };
*/
    json game_data;
    game_data["game"] = "Tetrithrone";
    game_data["setting"]["graphics"]["display"] = 600;

    CurrentData = game_data;
    /*Передаем данные из локальной переменной метода в локальную переменную класса, чтобы
    данными могли пользоваться другие методы класса */
}

void JsonManager::CreateJsonFile(const std::string& filename)
{
    currentFilename = filename; 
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
    currentFilename = filename; 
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
            file << CurrentData.dump(4);
            std::cout << CurrentData.dump(4) << endl;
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


void JsonManager::SetInt(const std::string& key, int value)
{
    CurrentData[key] = value;
}

void JsonManager::SetBool(const std::string& key, bool value)
{
    CurrentData[key] = value;
}


void JsonManager::Save()
{
    SaveToJson(CurrentData,currentFilename);
}