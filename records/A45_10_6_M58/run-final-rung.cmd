@echo off
if not exist "defect-archive.exe" call build.cmd
"defect-archive.exe" --n 45 --w 6 --d 10 --size 57 --threads 8 --hours 24 --seed 45010118 --seed-code "chain\\02_A45_10_6_M57_intermediate.blocks" --out "runs\\A45_10_6_M58-final-rung"
