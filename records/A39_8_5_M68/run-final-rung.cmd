@echo off
if not exist "seed-factory.exe" call build.cmd
"seed-factory.exe" --n 39 --w 5 --d 8 --size 67 --threads 8 --hours 24 --seed 39008118 --seed-code "chain\\02_A39_8_5_M67.blocks" --out "runs\\A39_8_5_M68-final-rung"
