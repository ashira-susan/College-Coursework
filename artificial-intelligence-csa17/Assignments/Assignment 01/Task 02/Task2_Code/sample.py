"""Operation counts on the 12-location sample map (pharmacy to Ward 2)."""
from task1 import build_adjacency, EDGES
from count import ALGS
adj = build_adjacency(EDGES)
for name, _, count in ALGS:
    c = count(adj, 'P', 'W2')
    print(f"{name:5} goal tests={c['goal']:>2}  expansions={c['expand']:>2}  "
          f"successors={c['succ']:>2}  insertions={c['insert']:>2}  comparisons={c['compare']}")
