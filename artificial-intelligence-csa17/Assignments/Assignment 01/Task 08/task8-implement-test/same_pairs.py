"""On the two largest graphs run_tests.py gives IDDFS nearby goals (<= 40 moves).
This script regenerates those exact pairs and runs BFS and UCS on them too,
so that all three algorithms are compared on identical start/goal pairs."""
import json, random
import numpy as np
from search import bfs, ucs, iddfs, SEED
from checks import test_graph, matrix, reference, judge

ALGOS = {"BFS": bfs, "UCS": ucs, "IDDFS": iddfs}
out = {}
for size in (100000, 1000000):
    n, edges, adj, *_ = test_graph(size)
    m = matrix(n, edges)
    rng = random.Random(SEED + size)
    tally = {a: 0 for a in ALGOS}
    for i in range(20):
        s = rng.randrange(size)
        hops, cost = reference(m, s)
        rng.randrange(size)                               # the far goal, not used here
        near = np.flatnonzero(hops[:size] <= 40)
        g = int(near[rng.randrange(len(near))])
        for a, fn in ALGOS.items():
            tally[a] += not judge(a, adj, fn(adj, s, g), s, g, hops, cost)
    out[size] = tally
    print(f"{size:,} junctions, 20 identical pairs within 40 moves, passed: {tally}", flush=True)
json.dump(out, open("results/same_pairs.json", "w"))
