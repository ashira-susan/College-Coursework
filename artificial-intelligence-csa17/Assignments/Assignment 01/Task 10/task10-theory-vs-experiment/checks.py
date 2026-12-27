"""Input validation, synthetic test graphs, reference answers and route checking.

The reference answers come from SciPy, so they do not share code with search.py."""
from collections import deque
import numpy as np
from scipy.sparse import csr_matrix
from scipy.sparse.csgraph import dijkstra
from search import hospital, build_adjacency, SIZES

def validate_edges(n, edges):
    """Preprocessing check designed in Task 1. Raises ValueError on bad input."""
    seen = set()
    for u, v, c in edges:
        if not (0 <= u < n and 0 <= v < n):
            raise ValueError("unknown node")
        if u == v:
            raise ValueError("self loop")
        if c <= 0:
            raise ValueError("cost must be positive")
        key = (u, v) if u < v else (v, u)
        if key in seen:
            raise ValueError("duplicate segment")
        seen.add(key)

def test_graph(size):
    """Hospital of `size` junctions + 1 sealed ward + a sealed 5-room pocket."""
    n, edges = hospital(*SIZES[size])
    sealed, pocket = n, list(range(n + 1, n + 6))
    edges = edges + [(a, a + 1, 8) for a in pocket[:-1]]
    n += 6
    validate_edges(n, edges)
    return n, edges, build_adjacency(n, edges), sealed, pocket

def matrix(n, edges):
    a = np.array(edges, dtype=np.int64)
    rows, cols = np.r_[a[:, 0], a[:, 1]], np.r_[a[:, 1], a[:, 0]]
    return csr_matrix((np.r_[a[:, 2], a[:, 2]], (rows, cols)), shape=(n, n))

def reference(m, source):
    """(fewest moves, cheapest cost) from source to every node; inf = unreachable."""
    hops = dijkstra(m, directed=True, indices=source, unweighted=True)
    cost = dijkstra(m, directed=True, indices=source)
    return hops, cost

def judge(algorithm, adj, path, start, goal, hops, cost):
    """Return '' if the answer is correct, otherwise the reason it is wrong."""
    if np.isinf(hops[goal]):
        return "" if path is None else "route returned for unreachable goal"
    if path is None:
        return "missed a reachable goal"
    if path[0] != start or path[-1] != goal:
        return "wrong end points"
    total = 0
    for a, b in zip(path, path[1:]):
        step = [c for t, c in adj[a] if t == b]
        if not step:
            return "route uses a missing corridor"
        total += step[0]
    if algorithm == "UCS":
        return "" if total == cost[goal] else "not the cheapest route"
    return "" if len(path) - 1 == hops[goal] else "not the fewest moves"
