"""Heap comparisons per location for three building shapes (full traversal)."""
import json, math, random
from count import c_ucs
rng = random.Random(7)

def graph(n, parent):
    adj = [[] for _ in range(n + 1)]            # last vertex stays isolated
    for v in range(1, n):
        u, w = parent(v), rng.randint(1, 10)
        adj[u].append((v, w)); adj[v].append((u, w))
    return adj

SHAPES = {'corridor': lambda v: v - 1,          # one long line
          'tree': lambda v: (v - 1) // 3,       # branching wings
          'star': lambda v: 0}                  # every ward off one hub
rows = []
for n in (1_000, 10_000, 100_000):
    for name, parent in SHAPES.items():
        c = c_ucs(graph(n, parent), 0, n)       # unreachable ward
        rows.append([n, name, c['compare'], c['compare'] / n, math.log2(n)])
        print(rows[-1], flush=True)
json.dump(rows, open('shapes.json', 'w'))
