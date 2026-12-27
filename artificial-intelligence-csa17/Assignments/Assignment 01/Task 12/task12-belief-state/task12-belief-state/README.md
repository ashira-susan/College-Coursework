# Task 12: Re-evaluate and Adapt the Design (Day 4)

CSA17 Artificial Intelligence, Assignment 1 (CO1). Ashira Bridget Susan S (192524316).

The robot knows only that it is at one of k junctions and must reach the pharmacy dock.
**All hospital graphs are synthetic test data.**

## Run
```
pip install -r requirements.txt
python -m unittest -v test_belief
python experiment.py          # about 4 min here -> results/main.json
python experiment.py large    # about 1 min here -> results/large.json
python analyse.py             # -> results/analysis.json
python figs12.py              # -> figures/
```
Run from this folder. Seed 192524316. Tested with Python 3.13.18, Linux, 2 cores.
Plans and counts are deterministic; timings are not. Pair merging at 10,000 junctions can store
over 20 million pair states, so it needs several GB of free memory.

## Files
| File | Purpose |
|---|---|
| search.py | original searches and graph generator |
| world.py | direction commands N E S W U D and the passage sensor |
| belief.py | sensorless BFS, conditional planner, recursive cross-check, pair merging |
| experiment.py, analyse.py, figs12.py | experiments, derived values, figures |
| test_belief.py | independent checks |
| results/ | console output (*_output.txt) and data (*.json) |

## Assumptions and failure modes
- A command with no passage leaves the robot in place, safely.
- The passage sensor is exact; a wrong reading could discard the true position.
- Symmetric layouts may have no plan; the planners report this.
- The sensorless search stops at 1,000,000 beliefs. Capped does not mean unsolvable.
- Plans minimise moves (worst case with the sensor), not travel seconds.
