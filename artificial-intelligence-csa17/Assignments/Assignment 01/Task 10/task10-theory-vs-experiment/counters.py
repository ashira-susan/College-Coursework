"""search.py's three algorithms with operation counters added.

generated = successor examinations (inner-loop passes, duplicates included)
expanded  = nodes whose neighbour list was scanned
frontier  = peak queue length (BFS), heap length (UCS), stack frames (IDDFS)
stored    = entries in the reached / cost / depth table"""
import heapq
from collections import deque
from search import path_to

def bfs(adj, s0, goal):
    gen = exp = 0; peak = 1
    parent, q = {s0: None}, deque([s0])
    path = [s0] if s0 == goal else None
    while q and path is None:
        s = q.popleft(); exp += 1
        for t, _ in adj[s]:
            gen += 1
            if t not in parent:
                parent[t] = s
                if t == goal:
                    path = path_to(parent, t); break
                q.append(t)
                if len(q) > peak: peak = len(q)
    return dict(path=path, generated=gen, expanded=exp, frontier=peak, stored=len(parent))

def ucs(adj, s0, goal):
    gen = exp = stale = 0; peak = 1; pushes = 1
    g, parent, h = {s0: 0}, {s0: None}, [(0, s0)]
    path = None
    while h:
        d, s = heapq.heappop(h)
        if d > g[s]:
            stale += 1; continue
        if s == goal:
            path = path_to(parent, s); break
        exp += 1
        for t, c in adj[s]:
            gen += 1
            if t not in g or d + c < g[t]:
                g[t], parent[t] = d + c, s
                heapq.heappush(h, (d + c, t)); pushes += 1
                if len(h) > peak: peak = len(h)
    return dict(path=path, generated=gen, expanded=exp, frontier=peak, stored=len(g),
                pushes=pushes, stale=stale)

def iddfs(adj, s0, goal):
    gen = exp = calls = 0; stack = 0
    before, limit = 0, 0
    while True:
        best, parent = {s0: 0}, {s0: None}
        def dls(s, depth):
            nonlocal gen, exp, calls, stack
            calls += 1
            if depth >= stack: stack = depth + 1
            if s == goal: return True
            if depth == limit: return False
            exp += 1
            for t, _ in adj[s]:
                gen += 1
                if depth + 1 < best.get(t, float("inf")):
                    best[t], parent[t] = depth + 1, s
                    if dls(t, depth + 1): return True
            return False
        found = dls(s0, 0)
        if found or len(best) == before:
            return dict(path=path_to(parent, goal) if found else None, generated=gen,
                        expanded=exp, frontier=stack, stored=len(best), calls=calls, D=limit)
        before, limit = len(best), limit + 1

COUNTED = {"BFS": bfs, "UCS": ucs, "IDDFS": iddfs}
