"""Fair comparison: how long does a stored BFS table take to build?"""
import json
from array import array
from collections import deque
from search import build_hospital
from experiment11 import timed

def build_bfs_table(adj):
    cost, parent = array('i', [-1]) * len(adj), array('i', [-1]) * len(adj)
    cost[0], q = 0, deque([0])
    while q:
        u = q.popleft()
        for v, w in adj[u]:
            if cost[v] < 0:
                cost[v], parent[v] = cost[u] + w, u; q.append(v)
    return cost, parent

out = []
for n in (1_000, 10_000, 100_000, 1_000_000, 2_000_000):
    adj, _ = build_hospital(n, 42)
    _, s, sd = timed(lambda: build_bfs_table(adj))
    out.append(dict(n=n, build_s=s, sd=sd)); print(out[-1], flush=True)
    del adj
json.dump(out, open('bfs_table.json', 'w'))
