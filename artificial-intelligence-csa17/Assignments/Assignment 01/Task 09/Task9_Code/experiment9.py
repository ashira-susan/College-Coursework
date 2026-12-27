"""Task 9: record performance.  Run:  python3 experiment9.py"""
import csv, gc, json, platform, random, statistics, time
from collections import deque
from search import *

SIZES = [1_000, 10_000, 100_000, 1_000_000]
ALGS = [('BFS', bfs), ('UCS', ucs), ('IDDFS', iddfs)]
RUNS, CAP = 5, 20_000_000                 # cap on IDDFS successors

def reference(adj, start):
    """Independent check: cheapest cost and fewest moves to every location."""
    cost, q = {start: 0}, deque([start])          # label-correcting search
    while q:
        u = q.popleft()
        for v, w in adj[u]:
            if cost[u] + w < cost.get(v, 10**18):
                cost[v] = cost[u] + w; q.append(v)
    hops, q = {start: 0}, deque([start])
    while q:
        u = q.popleft()
        for v, _ in adj[u]:
            if v not in hops:
                hops[v] = hops[u] + 1; q.append(v)
    return cost, hops

def run(name, fn, adj, s, g):
    try:
        if name == 'IDDFS': path, st = fn(adj, s, g, budget=CAP)
        else:               path, st = fn(adj, s, g)
        return path, st, False
    except TimeoutError as e:
        return None, e.args[0], True

results, average, setup = [], [], []
print('Python', platform.python_version(), '| graph seed 42 | goal seeds 43, 44, 45')
for n in SIZES:
    t = time.perf_counter(); adj, depth = build_hospital(n, 42)
    build = time.perf_counter() - t
    D = max(depth); E = sum(map(len, adj)) // 2
    pick = lambda seed, level: random.Random(seed).choice(
        [i for i in range(n - 1) if depth[i] == level])
    cases = [('start = goal', 0), ('near ward', adj[0][0][0]),
             ('middle ward', pick(45, D // 2)), ('deep ward', pick(43, D - 1)),
             ('unreachable', n - 1)]
    cost, hops = reference(adj, 0)
    setup.append(dict(n=n, E=E, D=D, build=build, goals=dict(cases)))
    print(f'\n=== n = {n:,}  corridors = {E:,}  max depth = {D}  build {build:.3f} s ===')
    for case, g in cases:
        for name, fn in ALGS:
            times = []
            for _ in range(RUNS):
                gc.collect()
                t = time.perf_counter(); path, st, capped = run(name, fn, adj, 0, g)
                times.append((time.perf_counter() - t) * 1000)
            r = dict(n=n, case=case, goal=g, alg=name, gen=st['gen'], exp=st['exp'],
                     front=st['front'], ms=statistics.mean(times),
                     sd=statistics.stdev(times), runs=times, capped=capped)
            if path:
                assert valid(adj, path, 0, g)
                r.update(depth=len(path) - 1, cost=path_cost(adj, path))
                r.update(cheapest=r['cost'] == cost[g], shortest=r['depth'] == hops[g])
                assert r['cheapest'] if name == 'UCS' else r['shortest']
                status = f"depth {r['depth']:>2} cost {r['cost']:>2} optimal {'yes' if r['cheapest'] else 'NO'}"
            else:
                assert capped or g not in cost
                status = 'STOPPED at cap' if capped else 'no route (correct)'
            results.append(r)
            print(f"{case:12} {name:5} gen {r['gen']:>10,} exp {r['exp']:>10,} "
                  f"frontier {r['front']:>7,} {status:28} {r['ms']:>10.3f} ms (sd {r['sd']:.3f})", flush=True)
    # average over 20 random wards, the whole batch timed 5 times
    goals = random.Random(44).sample(range(1, n - 1), 20)
    for name, fn in ALGS:
        times = []
        for _ in range(RUNS):
            gc.collect()
            t = time.perf_counter(); out = [fn(adj, 0, g) for g in goals]
            times.append((time.perf_counter() - t) * 1000 / 20)
        m = lambda xs: sum(xs) / len(xs)
        a = dict(n=n, alg=name, ms=m(times), sd=statistics.stdev(times),
                 gen=m([s['gen'] for _, s in out]), exp=m([s['exp'] for _, s in out]),
                 front=m([s['front'] for _, s in out]),
                 depth=m([len(p) - 1 for p, _ in out]),
                 cost=m([path_cost(adj, p) for p, _ in out]),
                 optimal=sum(path_cost(adj, p) == cost[g] for (p, _), g in zip(out, goals)))
        average.append(a)
        print(f"20 wards     {name:5} gen {a['gen']:>12,.1f} exp {a['exp']:>12,.1f} frontier {a['front']:>11,.1f} "
              f"depth {a['depth']:.2f} cost {a['cost']:.2f} optimal {a['optimal']}/20  {a['ms']:.3f} ms", flush=True)
    json.dump(dict(results=results, average=average, setup=setup), open('results9.json', 'w'))
    del adj, cost, hops; gc.collect()

keys = ['n','case','alg','goal','gen','exp','front','depth','cost','cheapest','ms','sd','runs','capped']
with open('results9.csv', 'w', newline='') as f:
    w = csv.DictWriter(f, keys, extrasaction='ignore'); w.writeheader(); w.writerows(results)
print('\nAll routes validated. Saved results9.json and results9.csv')
