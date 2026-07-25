@echo off
clang++ -std=c++20 -O3 -DNDEBUG -march=native -pthread "engine\\coordinated-reconstruction-hunter.cpp" -o "coordinated-reconstruction-hunter.exe"
if errorlevel 1 exit /b 1
echo Built coordinated-reconstruction-hunter.exe
