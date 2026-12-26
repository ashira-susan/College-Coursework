"""Task 5: worst-case time and memory as the hospital grows."""
import gc, json, sys, time, tracemalloc
from search import build_hospital, bfs, ucs, iddfs

SIZES = [1_000, 3_000, 10_000, 30_000, 100_000, 300_000, 1_000_000, 2_000_000]
ALGS = [('BFS', bfs), ('UCS', ucs), ('IDDFS', iddfs)]
out = []
for n in SIZES:
    # link_p=0: a pure tree, so that IDDFS can finish at every size
    tracemalloc.start()
    adj, depth = build_hospital(n, 42, link_p=0.0)
    graph_mb = tracemalloc.get_traced_memory()[0] / 1e6
    tracemalloc.stop()
    for name, fn in ALGS:
        best = 1e99
        for _ in range(5 if n <= 100_000 else 3):     # fastest run
            gc.collect()
            t = time.perf_counter(); path, st = fn(adj, 0, n - 1)
            best = min(best, time.perf_counter() - t)
        assert path is None                           # unreachable ward
        tracemalloc.start()                           # memory, separate run
        fn(adj, 0, n - 1)
        peak = tracemalloc.get_traced_memory()[1]
        tracemalloc.stop()
        r = dict(n=n, alg=name, ms=best * 1000, mem_kb=peak / 1000,
                 gen=st['gen'], front=st['front'], depth=max(depth),
                 graph_mb=graph_mb)
        out.append(r); print(r, flush=True)
    del adj; gc.collect()
    json.dump(out, open('growth.json', 'w'))
