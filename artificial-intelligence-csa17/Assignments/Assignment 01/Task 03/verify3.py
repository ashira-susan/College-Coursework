"""CSA17 A1 Task 3 - count operations and compare with the derived formulas.
All graphs are SYNTHETIC. Algorithms follow search.py, with counters added."""
import heapq, json, math, platform
from collections import deque
from search import hospital, build_adjacency, SIZES, SEED, sys

def bfs(adj, s0, goal):
    ex, peak = 0, 1
    seen, q = {s0}, deque([s0])
    if s0 == goal: return ex, peak, 1
    while q:
        s = q.popleft()
        for t, _ in adj[s]:
            ex += 1
            if t not in seen:
                seen.add(t)
                if t == goal: return ex, peak, len(seen)
                q.append(t); peak = max(peak, len(q))
    return ex, peak, len(seen)

def ucs(adj, s0, goal):
    ex, pushes, peak = 0, 1, 1
    g, h = {s0: 0}, [(0, s0)]
    while h:
        d, s = heapq.heappop(h)
        if d > g[s]: continue
        if s == goal: break
        for t, c in adj[s]:
            ex += 1
            if t not in g or d + c < g[t]:
                g[t] = d + c; heapq.heappush(h, (d + c, t))
                pushes += 1; peak = max(peak, len(h))
    return ex, peak, len(g), pushes

def iddfs(adj, s0, goal):
    calls = ex = stack = 0
    before, limit = 0, 0
    while True:
        best = {s0: 0}
        def dls(s, depth):
            nonlocal calls, ex, stack
            calls += 1; stack = max(stack, depth + 1)
            if s == goal: return True
            if depth == limit: return False
            for t, _ in adj[s]:
                ex += 1
                if depth + 1 < best.get(t, 10**9):
                    best[t] = depth + 1
                    if dls(t, depth + 1): return True
            return False
        found = dls(s0, 0)
        if found or len(best) == before:
            return ex, stack, len(best), calls, limit
        before, limit = len(best), limit + 1

def levels(adj, s0):
    dist, q = {s0: 0}, deque([s0])
    while q:
        s = q.popleft()
        for t, _ in adj[s]:
            if t not in dist: dist[t] = dist[s] + 1; q.append(t)
    return dist

def tree(b, depth):               # complete b-ary tree, child links only, unit cost
    n = sum(b**i for i in range(depth + 1))
    adj = [[] for _ in range(n)]
    for v in range(1, n): adj[(v - 1) // b].append((v, 1))
    return adj

R = {"tree": [], "hosp": [], "env": platform.python_version()}
print("== complete b-ary trees; goal = last node at depth d ==")
for b, d in [(2,3),(2,6),(2,10),(3,3),(3,6),(3,8),(4,5),(4,7)]:
    a = tree(b, d + 1); goal = sum(b**i for i in range(d + 1)) - 1
    pb = sum(b**i for i in range(1, d + 1))
    pu = sum(b**i for i in range(1, d + 2)) - b
    pi = sum((d + 1 - i) * b**i for i in range(d + 1))
    mb, mu, mi = bfs(a, 0, goal), ucs(a, 0, goal), iddfs(a, 0, goal)
    row = dict(b=b, d=d, pb=pb, mb=mb[0], pu=pu, mu=mu[0], pi=pi, mi=mi[3],
               qb=mb[1], qu=mu[1], si=mi[1], ti=mi[2])
    R["tree"].append(row); print(row)
    assert (pb, pu, pi) == (mb[0], mu[0], mi[3])
    assert mi[0] == mi[3] - (d + 1)

print("\n== synthetic hospital graphs; goal = a ward farthest (in moves) from node 0 ==")
for V in (1000, 10000, 100000):
    n, E = hospital(*SIZES[V]); adj = build_adjacency(n + 1, E)   # node n is sealed
    dist = levels(adj, 0); d = max(dist.values())
    far = max(v for v in dist if dist[v] == d)
    for label, goal in (("farthest", far), ("unreachable", n)):
        mb, mu = bfs(adj, 0, goal), ucs(adj, 0, goal)
        row = dict(V=n, E=len(E), d=d, case=label, bfs=mb[0], bq=mb[1], ucs=mu[0],
                   uq=mu[1], push=mu[3], delta=max(map(len, adj)))
        row["Cstar"] = None
        if label == "farthest":
            h, g = [(0,0)], {0:0}
            while h:
                c,u = heapq.heappop(h)
                if c > g[u]: continue
                for t,w in adj[u]:
                    if t not in g or c+w < g[t]: g[t]=c+w; heapq.heappush(h,(c+w,t))
            row["Cstar"] = g[goal]
        if V <= 10000:
            mi = iddfs(adj, 0, goal)
            D = mi[4]
            row.update(iex=mi[0], icalls=mi[3], istack=mi[1], D=D, ibound=len(E)*D*(D+1))
            assert mi[0] <= row["ibound"]
            if label == "unreachable":
                row["ilow"] = sum(len(adj[v])*(D - k) for v, k in dist.items() if k < D)
                assert row["ilow"] <= mi[0]
        assert mb[0] <= 2*len(E) and mu[0] <= 2*len(E) and mu[3] <= len(E) + 1
        R["hosp"].append(row); print(row)
    if V == 10000:
        c = [0]*(d+1)
        for x in dist.values(): c[x] += 1
        R["levels"] = c; print("nodes per level (10,000):", c)
print("seed", SEED, "python", R["env"], "- all assertions passed")
json.dump(R, open("results3.json", "w"))
