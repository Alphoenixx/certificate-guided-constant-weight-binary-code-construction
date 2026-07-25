@echo off
if not exist "defect-archive.exe" call build.cmd
"defect-archive.exe" --n 59 --w 6 --d 10 --size 97 --threads 8 --hours 24 --seed 59010158 --seed-code "chain\\02_A59_10_6_M97.blocks" --out "runs\\A59_10_6_M98-final-rung"
