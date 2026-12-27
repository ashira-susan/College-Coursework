"""Uninformed search for the hospital medicine-delivery robot."""
import heapq, random, sys, time
from collections import deque

def build_hospital(n, seed=42, link_p=0.05, isolated=1):
    """Tree-like hospital (blocks > floors > corridors > wards) plus a few
    cross-links between neighbouring locations. Vertex n-1 is left isolated."""
    rng = random.Random(seed)
    adj = [[] for _ in range(n)]
    def connect(u, v):
        w = rng.randint(1, 10)                      # travel time in units
        adj[u].append((v, w)); adj[v].append((u, w))
    depth = [0] * n
    parent, nxt, last = 0, 1, n - isolated
    while nxt < last:
        for _ in range(rng.randint(2, 5)):
            if nxt >= last: break
            connect(parent, nxt); depth[nxt] = depth[parent] + 1; nxt += 1
        parent += 1
    for u in range(1, last - 1):                    # loops between neighbours
        if depth[u] == depth[u + 1] and rng.random() < link_p:
            connect(u, u + 1)
    return adj, depth

def path_to(parent, goal):
    path = []
    while goal is not None:
        path.append(goal); goal = parent[goal]
    return path[::-1]

# 1. Iterative: Breadth-First Search (FIFO queue + explored set)
def bfs(adj, start, goal):
    st = dict(gen=0, exp=0, front=1)
    if start == goal: return [start], st
    parent = {start: None}
    q = deque([start])
    while q:
        u = q.popleft(); st['exp'] += 1
        for v, _ in adj[u]:
            st['gen'] += 1                          # basic operation
            if v not in parent:
                parent[v] = u
                if v == goal: return path_to(parent, v), st
                q.append(v)
        if len(q) > st['front']: st['front'] = len(q)
    return None, st

# 2. Iterative: Uniform-Cost Search (priority queue ordered by g)
def ucs(adj, start, goal):
    st = dict(gen=0, exp=0, front=1)
    g, parent = {start: 0}, {start: None}
    pq = [(0, start)]
    while pq:
        cost, u = heapq.heappop(pq)
        if cost > g[u]: continue                    # stale queue entry
        if u == goal: return path_to(parent, u), st
        st['exp'] += 1
        for v, w in adj[u]:
            st['gen'] += 1                          # basic operation
            if v not in g or cost + w < g[v]:
                g[v], parent[v] = cost + w, u
                heapq.heappush(pq, (cost + w, v))
        if len(pq) > st['front']: st['front'] = len(pq)
    return None, st

# 3. Recursive: Iterative Deepening DFS
def dls(adj, u, goal, limit, path, on_path, st, budget):
    if u == goal: return True, False
    if limit == 0: return False, True               # cut off
    st['exp'] += 1
    cutoff = False
    for v, _ in adj[u]:
        if v in on_path: continue                   # avoid cycles
        st['gen'] += 1                              # basic operation
        if st['gen'] > budget: raise TimeoutError
        path.append(v); on_path.add(v)
        if len(path) > st['front']: st['front'] = len(path)
        found, cut = dls(adj, v, goal, limit - 1, path, on_path, st, budget)
        if found: return True, False
        path.pop(); on_path.remove(v)
        cutoff = cutoff or cut
    return False, cutoff

def iddfs(adj, start, goal, budget=50_000_000):
    st = dict(gen=0, exp=0, front=1)
    limit = 0
    while True:
        path, on_path = [start], {start}
        try:
            found, cut = dls(adj, start, goal, limit, path, on_path, st, budget)
        except TimeoutError:
            raise TimeoutError(st)                  # keep the counts so far
        if found: return path, st
        if not cut: return None, st                 # whole space exhausted
        limit += 1

def path_cost(adj, p):
    return sum(min(w for v, w in adj[a] if v == b) for a, b in zip(p, p[1:]))

def valid(adj, p, s, g):
    return p[0] == s and p[-1] == g and all(
        any(v == b for v, _ in adj[a]) for a, b in zip(p, p[1:]))
