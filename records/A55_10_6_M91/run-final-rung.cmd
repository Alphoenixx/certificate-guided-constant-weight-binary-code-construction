@echo off
if not exist "seed-factory.exe" call build.cmd
"seed-factory.exe" --n 55 --w 6 --d 10 --size 90 --threads 8 --hours 24 --seed 55010151 --seed-code "chain\\04_A55_10_6_M90.blocks" --out "runs\\A55_10_6_M91-final-rung"
