# A48_8_5_M103 verification and search reproduction

**Respective engine:** Seed Factory — promoted-certificate ladder with elite leave diversification

## Deterministic result verification

From the repository root:

```text
python reproduce.py verify A48_8_5_M103
```

This proves the included lower bound independently of whether a stochastic search rerun finishes quickly.

## Compile with Clang on Windows

Run `build.cmd` in this directory. It compiles the exact preserved respective source under its descriptive filename.

## Rerun the final historical rung

Run `run-final-rung.cmd`. The trusted input is `chain/02_A48_8_5_M102.blocks` and the requested output cardinality is 103. Search is stochastic; validate any `FOUND.blocks` before replacing the canonical certificate.

## Complete chain

The `chain/` files are chronological starting/intermediate certificates. Each is itself a valid code. Earlier multi-rung steps follow the same one-rung protocol: compile, use rung M as `--size M`, run, independently validate M+1, and only then promote it.
