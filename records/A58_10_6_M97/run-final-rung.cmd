@echo off
if not exist "defect-archive.exe" call build.cmd
"defect-archive.exe" --n 58 --w 6 --d 10 --size 96 --threads 8 --hours 24 --seed 58010157 --seed-code "chain\\03_A58_10_6_M96.blocks" --out "runs\\A58_10_6_M97-final-rung"
