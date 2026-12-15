@echo off
g++ -std=c++17 -Wall -Wextra -Wpedantic main.cpp -o restaurant.exe
if errorlevel 1 (
  echo Compile failed. Make sure g++ is installed.
  pause
  exit /b 1
)
restaurant.exe
pause
