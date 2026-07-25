@echo off
if not exist "defect-archive.exe" call build.cmd
"defect-archive.exe" --n 61 --w 7 --d 12 --size 75 --threads 8 --hours 24 --seed 61012146 --seed-code "chain\\02_A61_12_7_M75_RECORD.blocks" --out "runs\\A61_12_7_M76-final-rung"
