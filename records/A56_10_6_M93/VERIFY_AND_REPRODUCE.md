# A56_10_6_M93 verification and search reproduction

**Respective engine:** Defect Archive — equal-objective basin sharing with time-sliced deep repair

## Deterministic result verification

From the repository root:

```text
python reproduce.py verify A56_10_6_M93
```

This proves the included lower bound independently of whether a stochastic search rerun finishes quickly.

## Compile with Clang on Windows

Run `build.cmd` in this directory. It compiles the exact preserved respective source under its descriptive filename.

## Rerun the final historical rung

Run `run-final-rung.cmd`. The trusted input is `chain/02_A56_10_6_M92.blocks` and the requested output cardinality is 93. Search is stochastic; validate any `FOUND.blocks` before replacing the canonical certificate.

## Complete chain

The `chain/` files are chronological starting/intermediate certificates. Each is itself a valid code. Earlier multi-rung steps follow the same one-rung protocol: compile, use rung M as `--size M`, run, independently validate M+1, and only then promote it.
