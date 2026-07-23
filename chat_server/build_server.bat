@echo off
g++ -std=c++17 -Iinclude src/main.cpp src/networking.cpp src/utils.cpp src/client_manager.cpp src/command_handler.cpp src/client_handler.cpp src/server.cpp -o chat_server.exe -lws2_32
if %errorlevel% == 0 (
    echo Сборка успешна! Запустите chat_server.exe
) else (
    echo Ошибка сборки.
)
pause