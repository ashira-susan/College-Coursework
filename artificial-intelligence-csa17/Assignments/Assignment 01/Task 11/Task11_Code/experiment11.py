"""Task 11: test the recommended design.  Run:  python3 experiment11.py"""
import gc, heapq, json, random, statistics, time, tracemalloc
from array import array
from collections import deque
from search import build_hospital, ucs, path_cost, valid

def build_table(adj, start=0, closed=None):
    """Preprocessing: one full Uniform-Cost Search from the pharmacy."""
    n = len(adj)
    cost = array('i', [-1]) * n               # -1 means unreachable
    parent = array('i', [-1]) * n
    cost[start], pq = 0, [(0, start)]
    while pq:
        c, u = heapq.heappop(pq)
        if c > cost[u]: continue
        for v, w in adj[u]:
            if closed and {u, v} == closed: continue
            if cost[v] < 0 or c + w < cost[v]:
                cost[v], parent[v] = c + w, u
                heapq.heappush(pq, (c + w, v))
    return cost, parent

def query(table, ward):
    """Answer one delivery request from the stored table."""
    cost, parent = table
    if cost[ward] < 0: return None            # unreachable: known at once
    path = []
    while ward >= 0:
        path.append(ward); ward = parent[ward]
    return path[::-1]

def bfs_costs(adj):
    """Travel time of the BFS route to every location (same tie-breaking)."""
    cost, q = {0: 0}, deque([0])
    while q:
        u = q.popleft()
        for v, w in adj[u]:
            if v not in cost:
                cost[v] = cost[u] + w; q.append(v)
    return cost

def timed(fn, runs=5):
    ts = []
    for _ in range(runs):
        gc.collect(); t = time.perf_counter(); out = fn()
        ts.append(time.perf_counter() - t)
    return out, statistics.mean(ts), statistics.stdev(ts)

def compare_all(adj, table):
    """BFS route cost against the optimum, over EVERY reachable ward."""
    b, opt = bfs_costs(adj), table[0]
    extra = [b[v] - opt[v] for v in range(1, len(adj)) if opt[v] >= 0]
    worse = [x for x in extra if x]
    return dict(wards=len(extra), worse_pct=100 * len(worse) / len(extra),
                mean_extra=sum(extra) / len(extra), max_extra=max(extra),
                mean_opt=sum(opt[v] for v in range(1, len(adj)) if opt[v] >= 0) / len(extra))

def main():
    out = dict(sizes=[], spread=[])
    for n in (1_000, 10_000, 100_000, 1_000_000, 2_000_000):
        adj, depth = build_hospital(n, 42)
        table, build_s, build_sd = timed(lambda: build_table(adj))
        tracemalloc.start(); tmp = build_table(adj)
        kept, peak = tracemalloc.get_traced_memory(); tracemalloc.stop(); del tmp
        goals = random.Random(44).sample(range(1, n - 1), 20)
        batch = lambda: [query(table, g) for _ in range(500) for g in goals]
        _, q_s, _ = timed(batch)
        for g in goals:                           # same cost as searching afresh?
            p = query(table, g)
            assert valid(adj, p, 0, g) and path_cost(adj, p) == table[0][g]
            if n <= 1_000_000:
                assert path_cost(adj, ucs(adj, 0, g)[0]) == table[0][g]
        assert query(table, n - 1) is None
        r = dict(n=n, build_s=build_s, build_sd=build_sd, table_mb=kept / 1e6,
                 peak_mb=peak / 1e6, query_us=q_s / 10_000 * 1e6,
                 **compare_all(adj, table))
        # close the first corridor on the route to the first sample ward
        route = query(table, goals[0]); cut = {route[0], route[1]}
        new, rebuild_s, _ = timed(lambda: build_table(adj, closed=cut), runs=3)
        r.update(rebuild_s=rebuild_s,
                 changed=sum(a != b for a, b in zip(table[0], new[0])),
                 lost=sum(a >= 0 and b < 0 for a, b in zip(table[0], new[0])))
        out['sizes'].append(r); print(r, flush=True)
        json.dump(out, open('results11.json', 'w'))
        del adj, table, new; gc.collect()

    # when does BFS become good enough?  vary the spread of travel times
    for wmax in (1, 2, 5, 10, 20, 50):
        adj, _ = build_hospital(100_000, 42)
        rng, w = random.Random(7), {}
        for u in range(len(adj)):
            adj[u] = [(v, w.setdefault((min(u, v), max(u, v)), rng.randint(1, wmax)))
                      for v, _ in adj[u]]
        r = dict(wmax=wmax, **compare_all(adj, build_table(adj)))
        out['spread'].append(r); print(r, flush=True)
    json.dump(out, open('results11.json', 'w'))
    print('All table routes validated against per-request UCS.')

if __name__ == '__main__':
    main()
