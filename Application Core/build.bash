g++ -std=c++17 -I"/home/daniil/Tetris Castle" main.cpp \
Game.cpp \
"/home/daniil/Tetris Castle/Gameplay File Setting/IsometricMap.cpp" \
"/home/daniil/Tetris Castle/Resource Managers/TextureManager.cpp" \
"/home/daniil/Tetris Castle/Data & Configuration/GameSetting.cpp" \
"/home/daniil/Tetris Castle/Data & Configuration/SettingManager.cpp" \
"/home/daniil/Tetris Castle/UI/ButtonUI.cpp" \
-lraylib -lGL -lm -lpthread -ldl -lrt -lX11 -o tetris_game