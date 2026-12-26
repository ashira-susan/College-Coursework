# Task 6: Recurrence relation for the recursive search

CSA17 Artificial Intelligence, Assignment 1 (CO1): hospital medicine-delivery robot.

The recursive strategy is the depth-limited search inside iterative deepening.
With `n = limit - depth` (remaining depth):

    T(n) = b*T(n-1) + c0 + (c1 + c2)*b,   T(0) = cz        (time, worst case)
    M(n) = 1 + M(n-1),                    M(0) = 1         (stack frames)

On a two-way graph with maximum degree D, the first call makes at most D
recursive calls and every later call at most D-1 (the parent is always rejected).

## Files

| File | Purpose |
|---|---|
| `search.py` | BFS, UCS, IDDFS and the synthetic hospital generator |
| `verify6.py` | Records every recursive call and checks the recurrences |
| `figs6.py` | Draws the report figures from `results6.json` |
| `output.txt` | Output of `verify6.py` from the run used in the report |
| `results6.json` | The same results as data |
| `figures/` | Figures used in the report |

## Run

    python verify6.py          # standard library only
    pip install -r requirements.txt
    python figs6.py

Random seed: 192524316. All graphs are synthetic test data, not a real hospital.
