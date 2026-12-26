"""Task 1 demo: the three uninformed strategies on a sample hospital map."""
import heapq
from collections import deque

EDGES = [('P','J',2), ('J','LA',6), ('J','LB',4), ('J','A2',14),   # J-A2: service ramp
         ('LA','A1',3), ('LA','A2',5), ('LB','B1',2), ('LB','B2',7),
         ('A1','W1',1), ('A2','W2',2), ('B1','W3',3), ('B2','W4',1), ('A2','B1',8)]

def build_adjacency(edges):                      # preprocessing, done once
    adj = {}
    for u, v, w in edges:
        adj.setdefault(u, []).append((v, w))
        adj.setdefault(v, []).append((u, w))
    return adj

def route(parent, v):
    path = []
    while v is not None:
        path.append(v); v = parent[v]
    return path[::-1]

def cost(adj, p):
    return sum(dict(adj[a])[b] for a, b in zip(p, p[1:]))

def bfs(adj, start, goal, log):
    if start == goal: return [start]
    parent, queue = {start: None}, deque([start])
    while queue:
        u = queue.popleft()
        for v, _ in adj[u]:
            if v not in parent:
                parent[v] = u
                if v == goal:
                    log.append((u, f'{v} is the goal'))
                    return route(parent, v)
                queue.append(v)
        log.append((u, ', '.join(queue)))
    return None

def ucs(adj, start, goal, log):
    g, parent = {start: 0}, {start: None}
    frontier = [(0, start)]
    while frontier:
        c, u = heapq.heappop(frontier)
        if c > g[u]: continue                    # stale entry
        if u == goal:
            log.append((f'{u} ({c})', 'goal removed: stop'))
            return route(parent, u)
        for v, w in adj[u]:
            if v not in g or c + w < g[v]:
                g[v], parent[v] = c + w, u
                heapq.heappush(frontier, (c + w, v))
        log.append((f'{u} ({c})', ', '.join(f'{v}:{d}' for d, v in sorted(frontier)
                                            if d == g[v])))
    return None

def dls(adj, u, goal, limit, path, visits):
    visits.append(u)
    if u == goal: return 'FOUND'
    if limit == 0: return 'CUTOFF'
    cut = False
    for v, _ in adj[u]:
        if v in path: continue                   # no cycles on this path
        path.append(v)
        result = dls(adj, v, goal, limit - 1, path, visits)
        if result == 'FOUND': return result
        path.pop()
        cut = cut or result == 'CUTOFF'
    return 'CUTOFF' if cut else 'FAILURE'

def iddfs(adj, start, goal, log):
    limit = 0
    while True:
        path, visits = [start], []
        result = dls(adj, start, goal, limit, path, visits)
        log.append((limit, visits, result))
        if result == 'FOUND': return path
        if result == 'FAILURE': return None
        limit += 1

if __name__ == '__main__':
    adj = build_adjacency(EDGES)
    for name, fn in [('BFS', bfs), ('UCS', ucs), ('IDDFS', iddfs)]:
        log = []
        p = fn(adj, 'P', 'W2', log)
        print(f'{name:5} route={" > ".join(p)}  moves={len(p)-1}  time={cost(adj, p)}')
        adj2 = build_adjacency(EDGES); adj2['X'] = []       # isolated ward
        print(f'      unreachable ward -> {fn(adj2, "P", "X", [])};  '
              f'start = goal -> {fn(adj, "P", "P", [])}')
