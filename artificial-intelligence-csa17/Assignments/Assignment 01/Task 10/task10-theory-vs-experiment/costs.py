"""Route quality for the farthest ward at each size (synthetic data): moves and travel seconds."""
import json
from search import bfs, ucs
from checks import test_graph
from bench import SIZES, distances, node_at

out = []
for size in SIZES:
    n, edges, adj, _, _ = test_graph(size)
    dist = distances(adj); goal = node_at(dist, max(dist.values()))
    row = {"size": size}
    for name, fn in (("BFS", bfs), ("UCS", ucs)):
        p = fn(adj, 0, goal)
        row[name] = {"moves": len(p) - 1, "seconds": sum(dict(adj[a])[b] for a, b in zip(p, p[1:]))}
    out.append(row); print(row)
json.dump(out, open("results/costs.json", "w"), indent=1)
