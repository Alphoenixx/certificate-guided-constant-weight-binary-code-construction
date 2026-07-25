# A54_12_7_M58 verification and search reproduction

**Respective engine:** Defect Archive — randomized leave-clique enumeration with diversified exact closure

## Deterministic result verification

From the repository root:

```text
python reproduce.py verify A54_12_7_M58
```

This proves the included lower bound independently of whether a stochastic search rerun finishes quickly.

## Compile with Clang on Windows

Run `build.cmd` in this directory. It compiles the exact preserved respective source under its descriptive filename.

## Rerun the final historical rung

Run `run-final-rung.cmd`. The trusted input is `chain/02_A54_12_7_M57_FOUND.blocks` and the requested output cardinality is 58. Search is stochastic; validate any `FOUND.blocks` before replacing the canonical certificate.

## Complete chain

The `chain/` files are chronological starting/intermediate certificates. Each is itself a valid code. Earlier multi-rung steps follow the same one-rung protocol: compile, use rung M as `--size M`, run, independently validate M+1, and only then promote it.
