@echo off
if not exist "seed-factory.exe" call build.cmd
"seed-factory.exe" --n 62 --w 8 --d 14 --size 57 --threads 8 --hours 24 --seed 62014138 --seed-code "chain\\01_A62_14_8_M57_PG27_PAD5.blocks" --out "runs\\A62_14_8_M58-final-rung"
