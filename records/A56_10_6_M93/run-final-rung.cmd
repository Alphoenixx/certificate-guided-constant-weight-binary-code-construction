@echo off
if not exist "defect-archive.exe" call build.cmd
"defect-archive.exe" --n 56 --w 6 --d 10 --size 92 --threads 8 --hours 24 --seed 56010153 --seed-code "chain\\02_A56_10_6_M92.blocks" --out "runs\\A56_10_6_M93-final-rung"
