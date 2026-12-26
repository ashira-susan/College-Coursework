"""Task 8 experiment: the same graphs and start/goal pairs for BFS, UCS and IDDFS.

    python run_tests.py                 # all four sizes
    python run_tests.py --budget 60     # shorter limit for slow IDDFS cases
"""
import argparse, json, platform, random, time
import multiprocessing as mp
import numpy as np
from search import bfs, ucs, iddfs, SEED
from checks import test_graph, matrix, reference, judge

ALGOS = {"BFS": bfs, "UCS": ucs, "IDDFS": iddfs}
SIZE_LIST = (1000, 10000, 100000, 1000000)

def _child(conn, fn, adj, s, g):
    t0 = time.perf_counter()
    path = fn(adj, s, g)
    conn.send((path, time.perf_counter() - t0))

def run_limited(fn, adj, s, g, budget):
    """Run one search in a forked process so that it can be stopped."""
    ctx = mp.get_context("fork")             # Linux / macOS
    here, there = ctx.Pipe(duplex=False)
    p = ctx.Process(target=_child, args=(there, fn, adj, s, g))
    p.start(); there.close()
    out = None
    if here.poll(budget):
        try:
            out = here.recv()
        except EOFError:
            p.join(); raise RuntimeError("search process crashed")
    p.kill(); p.join()
    return out                                # None = budget used up

def suite_cases(hops, size, sealed, pocket):
    """Fixed test cases, chosen by number of moves from the pharmacy (node 0)."""
    finite = hops[:size]
    D = int(finite.max())
    def at(k):                                # first node exactly k moves away
        return int(np.flatnonzero(finite == k)[0])
    return D, [("T1 start = goal", 0, 0), ("T2 next door", 0, at(1)),
               ("T3 near (10 moves)", 0, at(10)), ("T4 middle", 0, at(min(100, D // 2))),
               ("T5 farthest ward", 0, at(D)), ("T6 sealed ward", 0, sealed),
               ("T7 closed-off start", pocket[0], 0)]

def show(path):
    if path is None:
        return "none"
    return "-".join(map(str, path)) if len(path) <= 4 else f"{len(path)-1} moves"

def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--budget", type=float, default=300)
    args = ap.parse_args()
    R = {"seed": SEED, "budget": args.budget, "python": platform.python_version(),
         "system": platform.system() + " " + platform.machine(), "sizes": []}
    print("seed", SEED, "| python", R["python"], "|", R["system"], "| budget", args.budget, "s")
    for size in SIZE_LIST:
        t_size = time.perf_counter()
        n, edges, adj, sealed, pocket = test_graph(size)
        m = matrix(n, edges)
        refs = {0: reference(m, 0), pocket[0]: reference(m, pocket[0])}
        D, cases = suite_cases(refs[0][0], size, sealed, pocket)
        info = {"size": size, "V": n, "E": len(edges), "D": D, "cases": [], "random": {}}
        print(f"\n=== {size:,} junctions: V={n:,} E={len(edges):,} farthest={D} moves ===", flush=True)
        for name, s, g in cases:
            hops, cost = refs[s]
            unreachable = bool(np.isinf(hops[g]))
            row = {"case": name, "start": s, "goal": g,
                   "moves": None if unreachable else int(hops[g]),
                   "cost": None if unreachable else int(cost[g]), "results": {}}
            for algo, fn in ALGOS.items():
                out = run_limited(fn, adj, s, g, args.budget)
                if out is None:
                    res = {"status": "NOT COMPLETED", "output": "-", "seconds": None}
                else:
                    path, secs = out
                    why = judge(algo, adj, path, s, g, hops, cost)
                    total = None if path is None else sum(dict(adj[a])[b] for a, b in zip(path, path[1:]))
                    res = {"status": "PASS" if not why else "FAIL: " + why, "output": show(path),
                           "moves": None if path is None else len(path) - 1, "cost": total, "seconds": secs}
                row["results"][algo] = res
                print(f"{name:22s} goal={g:<8d} expect moves={row['moves']} cost={row['cost']} | "
                      f"{algo:5s} {res['output']} cost={res.get('cost')} -> {res['status']}", flush=True)
            info["cases"].append(row)

        # random pairs; IDDFS goals are drawn from within 40 moves on the largest graphs
        rng = random.Random(SEED + size)
        count = 300 if size == 1000 else 20
        tally = {a: [0, 0] for a in ALGOS}            # [passed, run]
        for i in range(count):
            s = rng.randrange(size)
            hops, cost = reference(m, s)
            g = rng.randrange(size)
            for algo in ("BFS", "UCS"):
                tally[algo][0] += not judge(algo, adj, ALGOS[algo](adj, s, g), s, g, hops, cost)
                tally[algo][1] += 1
            gi = g
            if size >= 100000:
                near = np.flatnonzero(hops[:size] <= 40)
                gi = int(near[rng.randrange(len(near))])
            tally["IDDFS"][0] += not judge("IDDFS", adj, iddfs(adj, s, gi), s, gi, hops, cost)
            tally["IDDFS"][1] += 1
        info["random"] = tally
        info["seconds"] = time.perf_counter() - t_size
        print("random pairs [passed, run]:", tally, f"| size finished in {info['seconds']:.0f} s", flush=True)
        R["sizes"].append(info)
        json.dump(R, open("results/results.json", "w"), indent=1)

if __name__ == "__main__":
    main()
