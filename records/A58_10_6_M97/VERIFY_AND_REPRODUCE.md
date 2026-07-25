# A58_10_6_M97 verification and search reproduction

**Respective engine:** Defect Archive — equal-objective multi-basin repair with randomized deep exchanges

## Deterministic result verification

From the repository root:

```text
python reproduce.py verify A58_10_6_M97
```

This proves the included lower bound independently of whether a stochastic search rerun finishes quickly.

## Compile with Clang on Windows

Run `build.cmd` in this directory. It compiles the exact preserved respective source under its descriptive filename.

## Rerun the final historical rung

Run `run-final-rung.cmd`. The trusted input is `chain/03_A58_10_6_M96.blocks` and the requested output cardinality is 97. Search is stochastic; validate any `FOUND.blocks` before replacing the canonical certificate.

## Complete chain

The `chain/` files are chronological starting/intermediate certificates. Each is itself a valid code. Earlier multi-rung steps follow the same one-rung protocol: compile, use rung M as `--size M`, run, independently validate M+1, and only then promote it.
