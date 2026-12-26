"""CSA17 A1 - design-stage check of BFS, UCS and recursive IDDFS.
All hospital graphs here are SYNTHETIC test data."""
import heapq, random, sys, time, json, platform
from collections import deque

SEED = 192524316
sys.setrecursionlimit(20000)

# ---------- preprocessing ----------
def build_adjacency(n, edges):
    adj = [[] for _ in range(n)]
    for u, v, c in edges:                 # corridors are two-way
        adj[u].append((v, c))
        adj[v].append((u, c))
    for nbrs in adj:
        nbrs.sort()                       # fixed tie-break order
    return adj

def path_to(parent, goal):
    path = [goal]
    while parent[path[-1]] is not None:
        path.append(parent[path[-1]])
    return path[::-1]

# ---------- 1. breadth-first search (iterative, FIFO queue) ----------
def bfs(adj, start, goal, trace=None):
    if start == goal:
        return [start]
    parent = {start: None}
    frontier = deque([start])
    while frontier:
        s = frontier.popleft()
        if trace is not None: trace.append(s)
        for t, _ in adj[s]:
            if t not in parent:
                parent[t] = s
                if t == goal:             # early goal test
                    return path_to(parent, t)
                frontier.append(t)
    return None

# ---------- 2. uniform-cost search (iterative, priority queue) ----------
def ucs(adj, start, goal, trace=None):
    g, parent = {start: 0}, {start: None}
    frontier = [(0, start)]
    while frontier:
        cost, s = heapq.heappop(frontier)
        if cost > g[s]:
            continue                      # stale entry
        if s == goal:                     # late goal test
            return path_to(parent, s)
        if trace is not None: trace.append(s)
        for t, c in adj[s]:
            new = cost + c
            if t not in g or new < g[t]:
                g[t], parent[t] = new, s
                heapq.heappush(frontier, (new, t))
    return None

# ---------- 3. iterative deepening (recursive depth-limited DFS) ----------
def dls(adj, s, goal, depth, limit, best, parent, trace):
    if trace is not None: trace.append(s)
    if s == goal:
        return True
    if depth == limit:
        return False
    for t, _ in adj[s]:
        if depth + 1 < best.get(t, float("inf")):   # depth table
            best[t], parent[t] = depth + 1, s
            if dls(adj, t, goal, depth + 1, limit, best, parent, trace):
                return True
    return False

def iddfs(adj, start, goal, trace=None):
    reached_before, limit = 0, 0
    while True:
        best, parent = {start: 0}, {start: None}
        mark = [] if trace is not None else None
        found = dls(adj, start, goal, 0, limit, best, parent, mark)
        if trace is not None: trace.append(mark)
        if found:
            return path_to(parent, goal)
        if len(best) == reached_before:   # no new state: unreachable
            return None
        reached_before, limit = len(best), limit + 1

# ---------- rejected variant: cycle check on current path only ----------
class Budget(Exception): pass

def iddfs_path_only(adj, start, goal, budget=5_000_000):
    count, on_path = 0, {start}
    def rec(s, left):
        nonlocal count
        count += 1
        if count > budget: raise Budget
        if s == goal: return True
        if left == 0: return False
        for t, _ in adj[s]:
            if t not in on_path:
                on_path.add(t)
                if rec(t, left - 1): return True
                on_path.discard(t)
        return False
    limit = 0
    try:
        while not rec(start, limit):
            limit += 1
    except Budget:
        return None, limit
    return count, limit

# ---------- synthetic data ----------
def hospital(blocks, floors, w, h, seed=SEED):
    rng = random.Random(seed)
    nid = lambda b, f, x, y: ((b * floors + f) * h + y) * w + x
    edges = []
    for b in range(blocks):
        for f in range(floors):
            for y in range(h):
                for x in range(w):
                    if x + 1 < w:
                        edges.append((nid(b,f,x,y), nid(b,f,x+1,y), rng.randint(5,15)))
                    if y + 1 < h and (x == 0 or rng.random() < 0.6):
                        edges.append((nid(b,f,x,y), nid(b,f,x,y+1), rng.randint(5,15)))
            if f + 1 < floors:            # two lifts per block
                for x, y in ((0, 0), (w-1, h-1)):
                    edges.append((nid(b,f,x,y), nid(b,f+1,x,y), rng.randint(30,60)))
        if b + 1 < blocks:                # ground-floor link bridge
            edges.append((nid(b,0,w-1,0), nid(b+1,0,0,0), rng.randint(20,40)))
    return blocks*floors*w*h, edges

SIZES = {1000:(2,5,10,10), 10000:(5,5,20,20),
         100000:(10,10,25,40), 1000000:(20,20,50,50)}

# worked example
NAMES = ["P","J1","J2","J3","J4","L1","L2","W","X"]
SMALL = [("P","J1",6),("P","J2",9),("J1","J2",5),("J1","J3",7),("J2","J3",6),
         ("J2","J4",35),("J4","W",10),("J3","L1",5),("L1","L2",12),("L2","W",6)]
def small_adj():
    i = {n:k for k,n in enumerate(NAMES)}
    return build_adjacency(len(NAMES), [(i[a],i[b],c) for a,b,c in SMALL]), i

def cost(adj, p):
    return sum(dict(adj[a])[b] for a, b in zip(p, p[1:]))
