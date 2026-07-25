@echo off
clang++ -std=c++20 -O3 -DNDEBUG -march=native -pthread "engine\\defect-archive.cpp" -o "defect-archive.exe"
if errorlevel 1 exit /b 1
echo Built defect-archive.exe
