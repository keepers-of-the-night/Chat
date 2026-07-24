@echo off
g++ -std=c++17 -Iinclude src/main.cpp src/networking.cpp src/receiver.cpp src/utils.cpp src/sender.cpp -o chat_client.exe -lws2_32
if %errorlevel% == 0 (
    echo Сборка успешна!
) else (
    echo Ошибка сборки.
)
pause