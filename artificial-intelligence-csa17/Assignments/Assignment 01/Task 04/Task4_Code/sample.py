"""Successors generated on the sample map for every possible ward."""
import json
from task1 import build_adjacency, EDGES
from search import bfs, ucs, iddfs
adj = build_adjacency(EDGES)
rows = [[t, *[fn(adj, 'P', t)[1]['gen'] for fn in (bfs, ucs, iddfs)]]
        for t in ['J','LB','LA','B1','B2','A1','A2','W1','W2','W3','W4']]
for r in rows: print(r)
json.dump(rows, open('sample.json', 'w'))
