# Task 8: Implement and test the search algorithms

CSA17 Artificial Intelligence, Assignment 1 (CO1): hospital medicine-delivery robot.

Breadth-first search, uniform-cost search and recursive iterative deepening,
tested on **synthetic** hospital graphs of 1,000 to 1,000,000 junctions.
Seed: 192524316.

## Run (Linux, macOS or WSL)

    pip install -r requirements.txt
    python -m unittest -v test_search   # hand-checked and brute-force tests
    python run_tests.py                 # four sizes, about 20 minutes
    python same_pairs.py                # identical pairs on the large graphs
    python mutants.py                   # can the checks catch faulty code?
    python figs8.py                     # figures

## Files

| File | Purpose |
|---|---|
| `search.py` | The three algorithms and the graph generator |
| `checks.py` | Input validation, SciPy reference answers, route checking |
| `run_tests.py` | Main experiment with a time limit per case (`--budget`, default 300 s) |
| `same_pairs.py` | BFS, UCS and IDDFS on identical nearby pairs |
| `test_search.py` | Unit tests |
| `mutants.py` | Four deliberately broken versions |
| `figs8.py` | Report figures |
| `results/` | Output of the run used in the report |
| `figures/` | Figures used in the report |

## Results of the reported run

| Method | Fixed cases passed | Wrong answers | Not completed |
|---|---|---|---|
| BFS | 28 of 28 | 0 | 0 |
| UCS | 28 of 28 | 0 | 0 |
| IDDFS | 24 of 28 | 0 | 4 |

The four unfinished runs are the farthest-ward and sealed-ward cases on the
100,000 and 1,000,000 graphs. They are unverified, not passed. Which runs finish
within the limit depends on the machine.
