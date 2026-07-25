@echo off
if not exist "seed-factory.exe" call build.cmd
"seed-factory.exe" --n 60 --w 7 --d 12 --size 73 --threads 8 --hours 24 --seed 60012144 --seed-code "chain\\03_A60_12_7_M73.blocks" --out "runs\\A60_12_7_M74-final-rung"
