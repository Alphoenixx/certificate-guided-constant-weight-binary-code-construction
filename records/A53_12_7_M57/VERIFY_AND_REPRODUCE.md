# A53_12_7_M57 verification and search reproduction

**Respective engine:** Seed Factory — affine-plane padding with degree-ordered near-root scans

## Deterministic result verification

From the repository root:

```text
python reproduce.py verify A53_12_7_M57
```

This proves the included lower bound independently of whether a stochastic search rerun finishes quickly.

## Compile with Clang on Windows

Run `build.cmd` in this directory. It compiles the exact preserved respective source under its descriptive filename.

## Rerun the final historical rung

Run `run-final-rung.cmd`. The trusted input is `chain/01_A53_12_7_M56_AG27_PAD4.blocks` and the requested output cardinality is 57. Search is stochastic; validate any `FOUND.blocks` before replacing the canonical certificate.

## Complete chain

The `chain/` files are chronological starting/intermediate certificates. Each is itself a valid code. Earlier multi-rung steps follow the same one-rung protocol: compile, use rung M as `--size M`, run, independently validate M+1, and only then promote it.
