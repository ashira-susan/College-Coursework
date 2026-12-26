"""Do the tests catch wrong code? Run four deliberately broken searches.

Same 300 random pairs on the 1,000-junction graph as run_tests.py."""
import heapq, json, random
from search import SEED, path_to
from checks import test_graph, matrix, reference, judge

def bfs_uses_stack(adj, s, g):                 # LIFO instead of FIFO
    parent, todo = {s: None}, [s]
    while todo:
        u = todo.pop()
        if u == g: return path_to(parent, g)
        for t, _ in adj[u]:
            if t not in parent:
                parent[t] = u; todo.append(t)
    return None

def ucs_tests_goal_early(adj, s, g):           # goal test when generated
    if s == g: return [s]
    best, parent, heap = {s: 0}, {s: None}, [(0, s)]
    while heap:
        d, u = heapq.heappop(heap)
        if d > best[u]: continue
        for t, c in adj[u]:
            if t not in best or d + c < best[t]:
                best[t], parent[t] = d + c, u
                if t == g: return path_to(parent, g)
                heapq.heappush(heap, (d + c, t))
    return None

def _deepen(adj, s, g, max_limit, plain_visited):
    for limit in range(max_limit + 1):
        best, parent = {s: 0}, {s: None}
        def dls(u, depth):
            if u == g: return True
            if depth == limit: return False
            for t, _ in adj[u]:
                new = t not in best
                if new or (not plain_visited and depth + 1 < best[t]):
                    best[t], parent[t] = depth + 1, u
                    if dls(t, depth + 1): return True
            return False
        if dls(s, 0): return path_to(parent, g)
    return None

def iddfs_plain_visited(adj, s, g):            # never re-enters a node
    return _deepen(adj, s, g, 80, True)

def iddfs_fixed_cap(adj, s, g):                # gives up after limit 20
    return _deepen(adj, s, g, 20, False)

MUTANTS = [("BFS", "Stack instead of queue", bfs_uses_stack),
           ("UCS", "Goal tested on generation", ucs_tests_goal_early),
           ("IDDFS", "Visited set, no depth table", iddfs_plain_visited),
           ("IDDFS", "Fixed limit of 20", iddfs_fixed_cap)]

if __name__ == "__main__":
    n, edges, adj, *_ = test_graph(1000)
    m = matrix(n, edges)
    out = []
    for algo, name, fn in MUTANTS:
        rng = random.Random(SEED + 1000)
        wrong, first = 0, None
        for _ in range(300):
            s = rng.randrange(1000)
            hops, cost = reference(m, s)
            g = rng.randrange(1000)
            why = judge(algo, adj, fn(adj, s, g), s, g, hops, cost)
            if why:
                wrong += 1; first = first or f"{s} to {g}: {why}"
        out.append(dict(algorithm=algo, fault=name, wrong=wrong, pairs=300, example=first))
        print(f"{algo:5s} | {name:28s} | wrong on {wrong}/300 | first: {first}")
    json.dump(out, open("results/mutants.json", "w"), indent=1)
