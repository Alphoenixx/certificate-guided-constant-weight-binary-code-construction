# Reproducible constant-weight-code lower-bound improvements

**Author:** Ankan Sadhu  
**Contact:** ankan-sadhu-br24-3003@gcect.ac.in

This repository is the clean audit and reproduction companion for sixteen explicit binary constant-weight-code certificates. It separates three claims that must never be conflated:

1. **Certificate verification is deterministic.** `python reproduce.py verify-all` checks row count, length, weight, uniqueness, maximum intersection, minimum distance, and SHA-256.
2. **Seed construction and padding are deterministic** when a generator is included. Zero-padding preserves weight and pairwise distance.
3. **Search rediscovery is stochastic.** The historical source and complete certificate ladder are preserved, but a bounded rerun is not a mathematical guarantee of rediscovery.

## One-command verification

```text
python reproduce.py verify-all
```

No compiler is needed to verify the results. To rebuild a historical search source on Windows, compile the `.cpp` inside that record's `engine/` directory with:

```text
clang++ -std=c++20 -O3 -DNDEBUG -march=native -pthread source.cpp -o search-engine.exe
```

The displayed engine names are descriptive rather than release-number labels. The preserved C++ files are the actual respective historical sources, renamed only at the file boundary.

## Results

| Record | supplied prior lower bound | certificate size | gain | respective engine |
|---|---:|---:|---:|---|
| `A38_8_5_M66` | 65 | 66 | +1 | Coordinated Reconstruction Hunter — heterogeneous shallow, medium, deep, and trade-ejection islands |
| `A39_8_5_M68` | 66 | 68 | +2 | Seed Factory — elite-island leave-clique manufacturing with cross-worker reseeding |
| `A44_10_6_M56` | 55 | 56 | +1 | Seed Factory — transversal-design padding with near-root leave scans |
| `A45_10_6_M58` | 57 | 58 | +1 | Defect Archive — stochastic conflict minimization with bounded exact exchange repair |
| `A46_10_6_M60` | 57 | 60 | +3 | Defect Archive — saturation-basin search with focused objective-one closure |
| `A47_8_5_M101` | 99 | 101 | +2 | Seed Factory — multi-seed Steiner portfolio with elite promotion |
| `A48_8_5_M103` | 102 | 103 | +1 | Seed Factory — promoted-certificate ladder with elite leave diversification |
| `A53_12_7_M57` | 56 | 57 | +1 | Seed Factory — affine-plane padding with degree-ordered near-root scans |
| `A54_12_7_M58` | 56 | 58 | +2 | Defect Archive — randomized leave-clique enumeration with diversified exact closure |
| `A55_10_6_M91` | 87 | 91 | +4 | Seed Factory — transversal-design ladder with repeated certificate promotion |
| `A56_10_6_M93` | 91 | 93 | +2 | Defect Archive — equal-objective basin sharing with time-sliced deep repair |
| `A58_10_6_M97` | 95 | 97 | +2 | Defect Archive — equal-objective multi-basin repair with randomized deep exchanges |
| `A59_10_6_M98` | 96 | 98 | +2 | Defect Archive — equal-objective multi-basin repair with randomized deep exchanges |
| `A60_12_7_M74` | 71 | 74 | +3 | Seed Factory — finite-field transversal design with elite leave reconstruction |
| `A61_12_7_M76` | 72 | 76 | +4 | Defect Archive — infeasible-space archiving with randomized enumeration and exact repair |
| `A62_14_8_M58` | 57 | 58 | +1 | Seed Factory — projective-plane padding with high-degree near-root reconstruction |

## Directory contract

- `records/<ID>/certificate/`: canonical final certificate.
- `records/<ID>/chain/`: starting and intermediate certificates in chronological order.
- `records/<ID>/generator/`: deterministic finite-geometry/design generator when applicable.
- `records/<ID>/engine/`: the respective historical C++ search source under a descriptive name.
- `records/<ID>/record.json`: concise provenance, transformation, engine, and outcome metadata.
- `tools/validate.py`: independent, generic validator.
- `audit/`: inventory and checksums tying this clean package to the supplied archive.

## Mathematical representation

A file has one binary word per non-comment line. For these families, `d=2(w-1)`. Therefore `d_H(x,y)>=d` is equivalent to `|supp(x)∩supp(y)|<=1`. The validator checks both formulations. A comment, log, checkpoint, objective value, or elite state is never accepted as a certificate.

## Reproduction protocol

1. Verify the starting rung.
2. If present, regenerate the design seed and compare it bytewise or structurally.
3. Compile the record's respective C++ source with Clang.
4. Use the parameters in `record.json` and the chronological chain as the trusted input sequence.
5. Treat only `FOUND.blocks` as a candidate.
6. Validate it independently before promotion to the next rung.
7. Record the command, random seed, wall time, source hash, input hash, output hash, and validation JSON.

The included final certificates make the mathematical lower bounds reproducible even when stochastic rediscovery takes longer than the original run.
