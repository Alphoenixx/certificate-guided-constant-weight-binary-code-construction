@echo off
if not exist "seed-factory.exe" call build.cmd
"seed-factory.exe" --n 44 --w 6 --d 10 --size 55 --threads 8 --hours 24 --seed 44010116 --seed-code "chain\\01_A44_10_6_M55_TD67_PAD2.blocks" --out "runs\\A44_10_6_M56-final-rung"
