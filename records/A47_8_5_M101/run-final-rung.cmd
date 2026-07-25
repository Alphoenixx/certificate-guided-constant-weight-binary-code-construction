@echo off
if not exist "seed-factory.exe" call build.cmd
"seed-factory.exe" --n 47 --w 5 --d 8 --size 100 --threads 8 --hours 24 --seed 47008151 --seed-code "chain\\01_A47_8_5_M100.blocks" --out "runs\\A47_8_5_M101-final-rung"
