@echo off
if not exist "coordinated-reconstruction-hunter.exe" call build.cmd
"coordinated-reconstruction-hunter.exe" --n 38 --w 5 --d 8 --target 66 --threads 3 --hours 24 --seed 14003823 --seed-code "chain\\01_A38_8_5_M65_start.blocks" --qmin 9 --qmax 12 --node-budget 5000000 --cand-limit 350000 --tt-limit 0 --top-roots 128 --expand-roots 6 --checkpoint-sec 30 --progress-sec 2 --out "runs\\A38_8_5_M66-final-rung"
