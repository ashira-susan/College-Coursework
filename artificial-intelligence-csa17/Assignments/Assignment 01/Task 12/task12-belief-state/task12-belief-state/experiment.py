"""Task 12 experiments. All hospital graphs are SYNTHETIC test data.
    python experiment.py          experiments A-C, E
    python experiment.py large    experiment D (large graphs)"""
import json, math, platform, random, statistics as st, sys, time
from search import SEED, bfs
from world import World
from belief import *

GRAPHS = {32: (1,2,4,4), 64: (2,2,4,4), 100: (2,2,5,5), 216: (2,3,6,6), 1000: (2,5,10,10)}
CAP, TRIALS, RUNS, KS = 1_000_000, 30, 5, (2, 4, 8)

def beliefs(W, k, n, kind="random", tag=0):
    """n start sets. 'same' = all k junctions give the same sensor reading (hardest for the sensor)"""
    rng = random.Random(SEED + 1000 * k + tag)
    groups = {}
    for s in range(W.n):
        groups.setdefault(W.walls[s], []).append(s)
    big = [g for _, g in sorted(groups.items()) if len(g) >= k]
    if kind == "same" and not big:
        return []
    return [frozenset(rng.sample(range(W.n) if kind == "random" else rng.choice(big), k)) for _ in range(n)]

def timed(fn, *a):
    ts = []
    for _ in range(RUNS):
        t = time.perf_counter(); out = fn(*a); ts.append(time.perf_counter() - t)
    return out, st.mean(ts)

def summary(x):
    return dict(median=st.median(x), min=min(x), max=max(x), mean=round(st.mean(x), 6))

def original_design(W, b):
    """unchanged design: assume a start, plan with BFS, execute blind. Returns how many of the
    k true positions dock, averaged over every junction of b being the assumed start."""
    ok = []
    for s0 in sorted(b):
        route = bfs(W.adj, s0, W.dock)
        plan = [next(a for a in range(6) if W.move[a][s] == t) for s, t in zip(route, route[1:])]
        ok.append(sum(run_plan(W, s, plan)[0] == W.dock for s in b))
    return st.mean(ok)

def trial(W, b):
    r = {}
    (plan, stored, gen), t = timed(conformant_bfs, W, b)
    ends = [run_plan(W, s, plan) for s in b]
    assert all(e[0] == W.dock for e in ends)
    r["none"] = dict(plan=len(plan), stored=stored, generated=gen, time=t, seconds=max(e[2] for e in ends))
    c, t = timed(contingent, W, b)
    assert c["solvable"]
    ends = [run_policy(W, s, b, c["policy"]) for s in b]
    assert all(e[0] == W.dock for e in ends) and max(e[1] for e in ends) == c["depth"]
    r["sensor"] = dict(plan=c["depth"], mean_moves=st.mean(e[1] for e in ends), stored=c["stored"],
                       generated=c["generated"], time=t, seconds=max(e[2] for e in ends))
    (plan, pairs), t = timed(pair_merge, W, b)
    ends = [run_plan(W, s, plan) for s in b]
    assert all(e[0] == W.dock for e in ends)
    r["pair"] = dict(plan=len(plan), stored=pairs, time=t, seconds=max(e[2] for e in ends))
    r["original_ok"] = original_design(W, b)
    return r

def main():
    R = dict(seed=SEED, python=platform.python_version(), cap=CAP, trials=TRIALS, runs=RUNS,
             main=[], growth=[])
    W = World(*GRAPHS[64])
    R["patterns_64"] = len(set(W.walls))
    for kind in ("random", "same"):                      # experiments A and B
        for k in (1,) + KS:
            if kind == "same" and k == 1:
                continue
            rows = [trial(W, b) for b in beliefs(W, k, TRIALS, kind)]
            row = dict(kind=kind, k=k, V=W.n, bound=sum(math.comb(W.n, i) for i in range(1, k + 1)),
                       original_success=sum(x["original_ok"] for x in rows) / (k * TRIALS), trials=rows)
            for m in ("none", "sensor", "pair"):
                row[m] = {key: summary([x[m][key] for x in rows]) for key in rows[0][m]}
            R["main"].append(row)
            print(f"B V=64 {kind:6s} k={k} original={row['original_success']:.2f} | "
                  + " | ".join(f"{m}: plan {row[m]['plan']['median']} stored {row[m]['stored']['median']}"
                               for m in ("none", "sensor", "pair")), flush=True)
    for V, dims in GRAPHS.items():                       # experiment C
        W = World(*dims)
        for k in KS:
            out = []
            for b in beliefs(W, k, 5, tag=1):
                t = time.perf_counter()
                try:
                    plan, stored, gen = conformant_bfs(W, b, CAP)
                    x = dict(done=True, plan=len(plan), stored=stored, generated=gen)
                except CapReached:
                    x = dict(done=False, plan=None, stored=CAP, generated=None)
                x["time"] = time.perf_counter() - t
                c = contingent(W, b); p, pairs = pair_merge(W, b)
                x.update(sensor_plan=c["depth"], sensor_stored=c["stored"], pair_plan=len(p), pair_stored=pairs)
                out.append(x)
            R["growth"].append(dict(V=W.n, k=k, trials=out))
            print(f"C V={W.n:>5} k={k} finished {sum(x['done'] for x in out)}/5 "
                  f"stored={[x['stored'] for x in out]} plan={[x['plan'] for x in out]}", flush=True)
    R["ring"] = ring_demo()                              # experiment E
    print("E ring of 6 identical junctions:", R["ring"])
    json.dump(R, open("results/main.json", "w"), indent=1)

class Ring(World):
    """failure case: 6 junctions on a loop; every command is a rotation or does nothing"""
    def __init__(self, n=6):
        self.n, self.dock, self.walls = n, 0, [3] * n
        self.move = [[(s + d) % n for s in range(n)] for d in (1, -1, 0, 0, 0, 0)]

def ring_demo():
    W, b = Ring(), frozenset([1, 3])
    plan, stored, _ = conformant_bfs(W, b)
    c = contingent(W, b)
    return dict(sensorless_plan=plan, beliefs_searched=stored, sensor_solvable=c["solvable"])

def large():
    out = []
    for dims in ((2,5,10,10), (5,5,20,20), (10,10,25,40)):
        W = World(*dims)
        for k in KS:
            b = beliefs(W, k, 1, tag=2)[0]
            t = time.perf_counter(); c = contingent(W, b); ts = time.perf_counter() - t
            assert c["solvable"]
            assert all(run_policy(W, s, b, c["policy"])[0] == W.dock for s in b)
            x = dict(V=W.n, k=k, sensor=dict(plan=c["depth"], stored=c["stored"], time=ts))
            if W.n < 100000:
                t = time.perf_counter(); p, pairs = pair_merge(W, b); tp = time.perf_counter() - t
                assert all(run_plan(W, s, p)[0] == W.dock for s in b)
                x["pair"] = dict(plan=len(p), stored=pairs, time=tp)
            out.append(x); print("D", x, flush=True)
    json.dump(out, open("results/large.json", "w"), indent=1)

if __name__ == "__main__":
    large() if "large" in sys.argv else main()
