# Task 10: Compare Theory with Experimental Behaviour

CSA17 Artificial Intelligence, Assignment 1 (CO1). Ashira Bridget Susan S (192524316).

BFS, UCS and recursive IDDFS on hospital route graphs. **All graphs are synthetic test data.**

## Run
```
pip install -r requirements.txt
python bench.py          # experiments 1-5 -> results/bench.json
python bench.py big      # IDDFS on 100,000 junctions (about 6.5 min here) -> results/big.json
python costs.py          # route travel times -> results/costs.json
python analyse.py        # ratios, fitted exponents -> results/analysis.json
python figs10.py         # figures/
```
Run from this folder. Seed 192524316. Tested with Python 3.13.18 on Linux, 2 cores, 7 GB.
Counts and routes are deterministic; timings vary (up to about 1.8x was seen here).

## Files
| File | Purpose |
|---|---|
| search.py | the three algorithms and the graph generator |
| checks.py | input validation and test graphs |
| counters.py | instrumented copies that count work |
| bench.py, costs.py | experiments |
| analyse.py, figs10.py | derived values and figures |
| results/*_output.txt | console output of the reported run |
| results/*.json | the same data, machine readable |

## Prediction
`results/prediction.json` comes from a one-off calculation made before `bench.py big` was run:
c = generated / (E*D*(D+1)) from the 1,000 and 10,000 farthest-ward runs, multiplied by the
100,000 graph's E*D*(D+1). It is kept unedited. The observed count was about 7% above its upper end.

## Assumptions and failure modes
- Static, fully known map; two-way corridors; positive travel times.
- Recursive IDDFS may raise RecursionError on very deep graphs and takes hours on far wards in large ones.
- IDDFS was not run to the farthest ward at 1,000,000 junctions; any figure for it is an extrapolation.
- One seed and one building family; fitted exponents are not proofs.
