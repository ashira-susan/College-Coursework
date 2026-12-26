"""Task 2: count every candidate operation and time each algorithm."""
import heapq, random, time, gc, json
from collections import deque
from search import build_hospital, bfs, ucs, iddfs

def new(): return dict(goal=0, expand=0, succ=0, insert=0, compare=0)

def c_bfs(adj, s, t):
    c = new(); c['goal'] += 1
    if s == t: return c
    seen, q = {s}, deque([s]); c['insert'] += 1
    while q:
        u = q.popleft(); c['expand'] += 1
        for v, _ in adj[u]:
            c['succ'] += 1
            if v not in seen:
                seen.add(v); c['goal'] += 1
                if v == t: return c
                q.append(v); c['insert'] += 1
    return c

class Key(tuple):                 # a heap entry that counts its comparisons
    n = 0
    def __lt__(self, other):
        Key.n += 1
        return tuple.__lt__(self, other)

def c_ucs(adj, s, t):
    c = new(); Key.n = 0
    g, pq = {s: 0}, [Key((0, s))]; c['insert'] += 1
    while pq:
        cost, u = heapq.heappop(pq)
        if cost > g[u]: continue
        c['goal'] += 1
        if u == t: break
        c['expand'] += 1
        for v, w in adj[u]:
            c['succ'] += 1
            if v not in g or cost + w < g[v]:
                g[v] = cost + w
                heapq.heappush(pq, Key((cost + w, v))); c['insert'] += 1
    c['compare'] = Key.n
    return c

def c_iddfs(adj, s, t):
    c = new(); path = {s}
    def dls(u, limit):
        c['goal'] += 1
        if u == t: return True, False
        if limit == 0: return False, True
        c['expand'] += 1; cut = False
        for v, _ in adj[u]:
            if v in path: continue
            c['succ'] += 1; c['insert'] += 1; path.add(v)
            found, k = dls(v, limit - 1)
            path.discard(v)
            if found: return True, False
            cut = cut or k
        return False, cut
    limit = 0
    while True:
        found, cut = dls(s, limit)
        if found or not cut: return c
        limit += 1

ALGS = [('BFS', bfs, c_bfs), ('UCS', ucs, c_ucs), ('IDDFS', iddfs, c_iddfs)]
if __name__ == '__main__':
    out = []
    for n in (1_000, 10_000, 100_000, 1_000_000):
        adj, _ = build_hospital(n, 42)
        goals = random.Random(44).sample(range(1, n - 1), 20)
        for name, run, count in ALGS:
            total = new()
            for t in goals:
                c = count(adj, 0, t)
                assert c['succ'] == run(adj, 0, t)[1]['gen']
                for k in c: total[k] += c[k]
            best = 1e99                       # fastest of 3 clean timings
            for _ in range(3):
                t0 = time.perf_counter()
                for t in goals: run(adj, 0, t)
                best = min(best, time.perf_counter() - t0)
            r = dict(n=n, alg=name, us=best / total['succ'] * 1e6,
                     ms=best / 20 * 1000, **{k: v / 20 for k, v in total.items()})
            out.append(r); print(r, flush=True)
            json.dump(out, open('counts.json', 'w'))
        del adj; gc.collect()
