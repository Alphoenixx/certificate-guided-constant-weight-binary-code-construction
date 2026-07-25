@echo off
if not exist "seed-factory.exe" call build.cmd
"seed-factory.exe" --n 53 --w 7 --d 12 --size 56 --threads 8 --hours 24 --seed 53012127 --seed-code "chain\\01_A53_12_7_M56_AG27_PAD4.blocks" --out "runs\\A53_12_7_M57-final-rung"
