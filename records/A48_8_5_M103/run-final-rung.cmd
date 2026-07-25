@echo off
if not exist "seed-factory.exe" call build.cmd
"seed-factory.exe" --n 48 --w 5 --d 8 --size 102 --threads 8 --hours 24 --seed 48008153 --seed-code "chain\\02_A48_8_5_M102.blocks" --out "runs\\A48_8_5_M103-final-rung"
