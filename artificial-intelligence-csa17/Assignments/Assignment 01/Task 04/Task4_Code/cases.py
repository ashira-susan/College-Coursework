"""Task 4: build best, average and worst cases and measure successors generated."""
import json, random, statistics, gc, time
from search import build_hospital, bfs, ucs, iddfs

def tree(b, d):
    """Perfect b-ary tree, child edges only, every step costs 1."""
    n = sum(b**i for i in range(d + 1))
    adj = [[(b*u + k, 1) for k in range(1, b+1) if b*u + k < n] for u in range(n)]
    return adj, n - b**d                      # index of the first leaf

def S(b, d): return sum(b**i for i in range(1, d + 1))

def formulas(b, d):
    early = sum(S(b, l) for l in range(1, d))
    return {'BFS':   (S(b, d-1) + 1, S(b, d-1) + (b**d + 1)/2, S(b, d)),
            'UCS':   (S(b, d), S(b, d), S(b, d)),
            'IDDFS': (early + d, early + (S(b, d) + d)/2, early + S(b, d))}

ALG = [('BFS', bfs), ('UCS', ucs), ('IDDFS', iddfs)]
out = {}

# A. exact check of the formulas, goal = every leaf in turn
rows = []
for b, d in [(3, 2), (3, 4), (3, 6), (4, 5)]:
    adj, first = tree(b, d)
    for name, fn in ALG:
        g = [fn(adj, 0, t)[1]['gen'] for t in range(first, len(adj))]
        got = (min(g), sum(g)/len(g), max(g))
        assert got == formulas(b, d)[name], (b, d, name, got)
        rows.append([b, d, name, *got])
        print('tree', rows[-1], flush=True)
out['tree'] = rows

# B. best / average / worst on the hospital graphs
rows, dist = [], {}
for n, k in [(1_000, 200), (10_000, 200), (100_000, 200), (1_000_000, 50)]:
    adj, depth = build_hospital(n, 42)
    goals = random.Random(44).sample(range(1, n - 1), k)
    for name, fn in ALG:
        best = fn(adj, 0, adj[0][0][0])[1]['gen']
        runs = [fn(adj, 0, t) for t in goals]
        g = [st['gen'] for _, st in runs]
        if n == 100_000:
            dist[name] = [(st['gen'], len(p) - 1,
                           sum(dict(adj[a])[c] for a, c in zip(p, p[1:]))) for p, st in runs]
        worst = None
        if name != 'IDDFS' or n <= 10_000:
            worst = fn(adj, 0, n - 1)[1]['gen']          # unreachable ward
        rows.append(dict(n=n, alg=name, best=best, mean=statistics.mean(g),
                         median=statistics.median(g), max=max(g), worst=worst))
        print(rows[-1], flush=True)
    del adj; gc.collect()
out['hospital'], out['dist'] = rows, dist

# C. cheap-corridor detour: ward is one move away but costs 10
rows = []
for d in (4, 6, 8):
    wing, _ = tree(3, d)
    ward = len(wing)
    wing[0] = wing[0] + [(ward, 10)]            # listed after the wing doors
    wing.append([])
    rows.append([ward, *[fn(wing, 0, ward)[1]['gen'] for _, fn in ALG]])
    print('detour', rows[-1], flush=True)
out['detour'] = rows

# D. one long corridor (b = 1)
rows = []
for d in (10, 100, 900):
    adj = [[(i+1, 1)] if i < d else [] for i in range(d+1)]
    rows.append([d, *[fn(adj, 0, d)[1]['gen'] for _, fn in ALG]])
    assert rows[-1][3] == d*(d+1)//2
    print('corridor', rows[-1], flush=True)
out['corridor'] = rows

# E. what causes the IDDFS worst case: vary the share of loops
rows = []
for p in (0.0, 0.01, 0.02, 0.05):
    adj, _ = build_hospital(10_000, 42, link_p=p)
    loops = sum(map(len, adj))//2 - (9999 - 1)
    r = [p, loops]
    for name, fn in ALG[::2]:
        r.append(fn(adj, 0, 9999)[1]['gen'])
    rows.append(r); print('loops', r, flush=True)
out['loops'] = rows
json.dump(out, open('cases.json', 'w'))
