g++ -std=c++17 -I"/home/daniil/Tetris Castle" main.cpp \
Game.cpp \
"/home/daniil/Tetris Castle/scr/Gameplay File Setting/IsometricMap.cpp" \
"/home/daniil/Tetris Castle/scr/Resource Managers/TextureManager.cpp" \
"/home/daniil/Tetris Castle/scr/Data & Configuration/GameSetting.cpp" \
"/home/daniil/Tetris Castle/scr/Data & Configuration/DataSetting.cpp" \
"/home/daniil/Tetris Castle/scr/UI/ButtonUI.cpp" \
"/home/daniil/Tetris Castle/scr/Gameplay File Setting/BuildMechanic.cpp" \
"/home/daniil/Tetris Castle/scr/Gameplay File Setting/tetrisMain.cpp" \
-lraylib -lGL -lm -lpthread -ldl -lrt -lX11 -o tetris_game

