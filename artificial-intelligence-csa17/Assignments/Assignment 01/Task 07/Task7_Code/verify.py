"""Task 7: check the solved recurrence against the recursive search itself."""
import gc, json, time
from search import build_hospital

def dls(adj, u, goal, limit, on_path, st):
    st['calls'] += 1
    st['depth'] = max(st['depth'], len(on_path))
    if u == goal: return True
    if limit == 0: return False
    for v, _ in adj[u]:
        if v in on_path: continue
        st['succ'] += 1
        on_path.add(v)
        found = dls(adj, v, goal, limit - 1, on_path, st)
        on_path.remove(v)
        if found: return True
    return False

def run(adj, limit):                      # worst case: the goal is absent
    st = dict(calls=0, succ=0, depth=0)
    dls(adj, 0, -1, limit, {0}, st)
    return st

def tree(b, d):
    n = sum(b**i for i in range(d + 1))
    return [[(b*u + k, 1) for k in range(1, b+1) if b*u + k < n] for u in range(n)]

out = dict(perfect=[], hospital=[])
for b, top in [(1, 14), (2, 18), (3, 12), (4, 10), (5, 8)]:
    adj, total = tree(b, top), 0
    for l in range(top + 1):
        st = run(adj, l)
        calls = l + 1 if b == 1 else (b**(l+1) - 1) // (b - 1)
        total += st['calls']
        closed = (l+1)*(l+2)//2 if b == 1 else (b*(b**(l+1)-1)//(b-1) - (l+1)) // (b-1)
        assert st['calls'] == calls and st['succ'] == calls - 1
        assert total == closed and st['depth'] == l + 1
        gc.collect(); best = 1e9
        for _ in range(3):
            t = time.perf_counter(); run(adj, l); best = min(best, time.perf_counter() - t)
        out['perfect'].append(dict(b=b, l=l, total=total, us=best / calls * 1e6,
                                   ms=best * 1000, **st))
    print(f'b={b}: limits 0..{top} all match (C(l), S(l), sum and stack depth)')

adj, depth = build_hospital(1_000_000, 42, link_p=0.0)
for l in range(max(depth) + 1):
    st = run(adj, l); out['hospital'].append(dict(l=l, **st)); print('hospital', l, st)
json.dump(out, open('verify.json', 'w'))
