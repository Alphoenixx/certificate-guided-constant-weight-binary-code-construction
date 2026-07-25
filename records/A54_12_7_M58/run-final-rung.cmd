@echo off
if not exist "defect-archive.exe" call build.cmd
"defect-archive.exe" --n 54 --w 7 --d 12 --size 57 --threads 8 --hours 24 --seed 54012128 --seed-code "chain\\02_A54_12_7_M57_FOUND.blocks" --out "runs\\A54_12_7_M58-final-rung"
