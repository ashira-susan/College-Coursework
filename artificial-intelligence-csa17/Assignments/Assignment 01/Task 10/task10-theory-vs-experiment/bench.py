"""Task 10 experiments. All graphs are SYNTHETIC test data.

    python bench.py          # experiments 1-5 (a few minutes)
    python bench.py big      # experiment 6: one long IDDFS run on 100,000 junctions"""
import gc, json, platform, random, statistics, sys, time, tracemalloc
from collections import deque
import search
from search import SEED
from checks import test_graph
from counters import COUNTED

SIZES = (1000, 10000, 100000, 1000000)
PLAIN = {"BFS": search.bfs, "UCS": search.ucs, "IDDFS": search.iddfs}
RUNS = 5

def distances(adj, s0=0):
    d, q = {s0: 0}, deque([s0])
    while q:
        s = q.popleft()
        for t, _ in adj[s]:
            if t not in d:
                d[t] = d[s] + 1; q.append(t)
    return d

def node_at(dist, k):
    return min(v for v, x in dist.items() if x == k)

def timed(fn, *a):
    ts = []
    for _ in range(RUNS):
        gc.collect()
        t = time.perf_counter(); out = fn(*a); ts.append(time.perf_counter() - t)
    return out, statistics.mean(ts), statistics.pstdev(ts)

def measure(algo, adj, goal):
    c = COUNTED[algo](adj, 0, goal)
    path, mean, sd = timed(PLAIN[algo], adj, 0, goal)
    assert path == c.pop("path"), "counter version disagrees with search.py"
    c.update(time=mean, sd=sd, moves=None if path is None else len(path) - 1)
    return c

def peak_bytes(algo, adj, goal):
    gc.collect(); tracemalloc.start()
    PLAIN[algo](adj, 0, goal)
    peak = tracemalloc.get_traced_memory()[1]; tracemalloc.stop()
    return peak

def main():
    R = {"seed": SEED, "python": platform.python_version(), "runs": RUNS,
         "scale": [], "depth": [], "fixed_depth": []}
    for size in SIZES:
        n, edges, adj, sealed, _ = test_graph(size)
        dist = distances(adj); D = max(dist.values())
        row = {"size": size, "V": n, "E": len(edges), "D": D, "delta": max(map(len, adj)),
               "reachable": len(dist), "cases": {}}
        # exact lower bound on IDDFS work for the sealed-ward case (Task 3, eq. 16)
        row["lower"] = sum(len(adj[v]) * (D + 1 - k) for v, k in dist.items())
        for case, goal in (("farthest", node_at(dist, D)), ("sealed", sealed)):
            row["cases"][case] = {}
            for algo in ("BFS", "UCS", "IDDFS"):
                if algo == "IDDFS" and size > 10000:
                    continue
                m = measure(algo, adj, goal)
                m["bytes"] = peak_bytes(algo, adj, goal)
                row["cases"][case][algo] = m
                print(f"E1 {size:>8,} {case:8s} {algo:5s} gen={m['generated']:>11,} exp={m['expanded']:>10,} "
                      f"frontier={m['frontier']:>6,} stored={m['stored']:>9,} bytes={m['bytes']:>11,} "
                      f"time={m['time']:.4f}s sd={m['sd']:.4f}", flush=True)
        R["scale"].append(row)
        if size >= 10000:                                   # experiment 3: same depth, bigger map
            for algo in ("BFS", "UCS", "IDDFS"):
                m = measure(algo, adj, node_at(dist, 40))
                R["fixed_depth"].append(dict(size=size, algo=algo, **m))
                print(f"E3 {size:>8,} d=40 {algo:5s} gen={m['generated']:>9,} time={m['time']:.4f}s", flush=True)
        if size == 1000000:                                 # experiment 2: depth sweep
            for d in (10, 20, 30, 40, 60, 80, 100):
                for algo in ("BFS", "UCS", "IDDFS"):
                    m = measure(algo, adj, node_at(dist, d))
                    R["depth"].append(dict(d=d, algo=algo, ball=sum(1 for x in dist.values() if x <= d), **m))
                    print(f"E2 d={d:<4d}{algo:5s} gen={m['generated']:>10,} frontier={m['frontier']:>5,} "
                          f"stored={m['stored']:>7,} time={m['time']:.4f}s", flush=True)
            R["gc"] = []                                    # experiment 5: interpreter overhead
            for algo in ("BFS", "UCS"):
                for on in (True, False):
                    ts = []
                    for _ in range(RUNS):
                        gc.collect()
                        if not on: gc.disable()
                        t = time.perf_counter(); PLAIN[algo](adj, 0, sealed); ts.append(time.perf_counter() - t)
                        gc.enable()
                    R["gc"].append(dict(algo=algo, gc=on, time=statistics.mean(ts)))
                    print(f"E5 {algo} gc={'on' if on else 'off'} {statistics.mean(ts):.3f}s", flush=True)

    # experiment 4a: tie-breaking, ten random neighbour orders on the 10,000 graph
    n, edges, adj, _, _ = test_graph(10000)
    dist = distances(adj); goal = node_at(dist, 61)
    R["ties"] = {a: [] for a in COUNTED}
    for k in range(10):
        rng = random.Random(SEED + k)
        shuffled = [rng.sample(nb, len(nb)) for nb in adj]
        for a, fn in COUNTED.items():
            R["ties"][a].append(fn(shuffled, 0, goal)["generated"])
    for a, v in R["ties"].items():
        print(f"E4 ties {a:5s} min={min(v):,} max={max(v):,}")

    # experiment 4b: control graph where the tree theory should hold (ternary tree)
    R["tree"] = []
    for d in range(4, 11):
        size = sum(3**i for i in range(d + 1))
        tree = [[] for _ in range(size)]
        for v in range(1, size):
            tree[(v - 1) // 3].append((v, 1))
        m = {a: fn(tree, 0, size - 1) for a, fn in COUNTED.items()}
        row = dict(d=d, V=size, bfs=m["BFS"]["generated"], bfs_theory=size - 1,
                   frontier=m["BFS"]["frontier"], frontier_theory=3**d - 1,
                   iddfs=m["IDDFS"]["calls"], iddfs_theory=sum((d + 1 - i) * 3**i for i in range(d + 1)))
        R["tree"].append(row); print("E4 tree", row)
    json.dump(R, open("results/bench.json", "w"), indent=1)

def big():
    n, edges, adj, sealed, _ = test_graph(100000)
    dist = distances(adj); D = max(dist.values())
    goal = node_at(dist, D)
    t = time.perf_counter(); m = COUNTED["IDDFS"](adj, 0, goal); secs = time.perf_counter() - t
    assert len(m.pop("path")) - 1 == D
    m.update(time=secs, V=n, E=len(edges), d=D)
    print("E6 IDDFS 100,000 farthest ward:", m)
    json.dump(m, open("results/big.json", "w"))

if __name__ == "__main__":
    big() if "big" in sys.argv else main()
