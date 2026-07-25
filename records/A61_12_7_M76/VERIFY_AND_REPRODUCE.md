# A61_12_7_M76 verification and search reproduction

**Respective engine:** Defect Archive — infeasible-space archiving with randomized enumeration and exact repair

## Deterministic result verification

From the repository root:

```text
python reproduce.py verify A61_12_7_M76
```

This proves the included lower bound independently of whether a stochastic search rerun finishes quickly.

## Compile with Clang on Windows

Run `build.cmd` in this directory. It compiles the exact preserved respective source under its descriptive filename.

## Rerun the final historical rung

Run `run-final-rung.cmd`. The trusted input is `chain/02_A61_12_7_M75_RECORD.blocks` and the requested output cardinality is 76. Search is stochastic; validate any `FOUND.blocks` before replacing the canonical certificate.

## Complete chain

The `chain/` files are chronological starting/intermediate certificates. Each is itself a valid code. Earlier multi-rung steps follow the same one-rung protocol: compile, use rung M as `--size M`, run, independently validate M+1, and only then promote it.
