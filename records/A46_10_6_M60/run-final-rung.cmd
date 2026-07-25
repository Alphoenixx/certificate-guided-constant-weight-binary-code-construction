@echo off
if not exist "defect-archive.exe" call build.cmd
"defect-archive.exe" --n 46 --w 6 --d 10 --size 59 --threads 8 --hours 24 --seed 46010120 --seed-code "chain\\04_A46_10_6_M59_start.blocks" --out "runs\\A46_10_6_M60-final-rung"
