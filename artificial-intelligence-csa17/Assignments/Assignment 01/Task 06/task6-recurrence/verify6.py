"""Task 6: check the recurrence for the recursive depth-limited search.

Every graph here is SYNTHETIC. instrumented_dls() is search.dls() with a record
of what each call did; run this file to reproduce all numbers in the report."""
import json, platform
from collections import Counter
from search import (hospital, build_adjacency, dls, small_adj, NAMES, SIZES, SEED)

INF = float("inf")

def instrumented_dls(adj, start, goal, limit):
    """Return the call tree of one depth-limited search."""
    best = {start: 0}
    def rec(s, depth):
        call = {"s": s, "n": limit - depth, "exam": 0, "children": [],
                "rejected": [], "found": False, "kind": "internal"}
        if s == goal:
            call.update(found=True, kind="goal"); return call
        if depth == limit:
            call["kind"] = "cutoff"; return call
        for t, _ in adj[s]:
            call["exam"] += 1
            if depth + 1 < best.get(t, INF):
                best[t] = depth + 1
                child = rec(t, depth + 1)
                call["children"].append(child)
                if child["found"]:
                    call["found"] = True; return call
            else:
                call["rejected"].append(t)
        return call
    return rec(start, 0)

def walk(c):
    yield c
    for k in c["children"]:
        yield from walk(k)

def totals(tree):
    calls = list(walk(tree))
    return len(calls), sum(c["exam"] for c in calls)

# ---------- recurrences, evaluated exactly as written ----------
def C(n, b):                       # calls
    return 1 if n == 0 else 1 + b * C(n - 1, b)

def E(n, b, extra=0):              # examinations; extra = 1 if parent link exists
    return 0 if n == 0 else b + extra + b * E(n - 1, b, extra)

def E_root(n, b):                  # root of an undirected b-ary tree
    return 0 if n == 0 else b + b * E(n - 1, b, 1)

def C_bound(n, D):                 # graph, maximum degree D, root call
    return 1 if n == 0 else 1 + D * C(n - 1, D - 1)

def E_bound(n, D):
    def inner(m):
        return 0 if m == 0 else D + (D - 1) * inner(m - 1)
    return 0 if n == 0 else D + D * inner(n - 1)

def tree(b, depth, undirected):
    size = sum(b**i for i in range(depth + 1))
    adj = [[] for _ in range(size)]
    for v in range(1, size):
        p = (v - 1) // b
        adj[p].append((v, 1))
        if undirected:
            adj[v].append((p, 1))
    return adj

def same_order_as_search(adj, start, goal, limit):
    trace = []
    dls(adj, start, goal, 0, limit, {start: 0}, {start: None}, trace)
    return trace == [c["s"] for c in walk(instrumented_dls(adj, start, goal, limit))]

R = {"python": platform.python_version(), "seed": SEED}

print("== 1. complete b-ary trees, goal absent (every branch searched) ==")
R["trees"] = []
for b, n in [(2,3),(2,6),(2,10),(3,3),(3,5),(3,8),(4,4),(4,6)]:
    down = instrumented_dls(tree(b, n, False), 0, -1, n)
    both = instrumented_dls(tree(b, n, True), 0, -1, n)
    row = dict(b=b, n=n, C=C(n,b), calls=totals(down)[0], E=E(n,b), exam=totals(down)[1],
               Eu=E_root(n,b), examu=totals(both)[1], callsu=totals(both)[0])
    assert (row["C"], row["E"]) == (row["calls"], row["exam"])
    assert (row["C"], row["Eu"]) == (row["callsu"], row["examu"])
    R["trees"].append(row); print(row)

print("\n== 2. worked example, nine-node graph, goal W, limit 3 ==")
adj, i = small_adj()
assert same_order_as_search(adj, i["P"], i["W"], 3)
def show(c, pad=0):
    print("  " * pad + f"{NAMES[c['s']]} n={c['n']} {c['kind']} exam={c['exam']} "
          f"rejected={[NAMES[t] for t in c['rejected']]}")
    for k in c["children"]:
        show(k, pad + 1)
ex = instrumented_dls(adj, i["P"], i["W"], 3); show(ex)
def named(c):
    size, work = totals(c)
    return dict(name=NAMES[c["s"]], n=c["n"], kind=c["kind"], exam=c["exam"], found=c["found"],
                rejected=[NAMES[t] for t in c["rejected"]], size=size, work=work,
                children=[named(k) for k in c["children"]])
R["example"] = named(ex)

print("\n== 3. synthetic hospital graph, 1,000 states, goal absent ==")
n_states, edges = hospital(*SIZES[1000])
adj = build_adjacency(n_states, edges)
Delta = max(map(len, adj))
R["Delta"], R["hosp"] = Delta, []
for limit in range(1, 13):
    assert same_order_as_search(adj, 0, -1, limit)
    t = instrumented_dls(adj, 0, -1, limit)
    calls, exams = totals(t)
    for c in walk(t):                       # invariants used in the derivation
        if c["kind"] == "internal":
            assert c["exam"] == len(adj[c["s"]])
            assert all(k["n"] == c["n"] - 1 for k in c["children"])
            limit_calls = Delta if c is t else Delta - 1
            assert len(c["children"]) <= limit_calls
    assert calls <= C_bound(limit, Delta) and exams <= E_bound(limit, Delta)
    row = dict(n=limit, calls=calls, exam=exams, Cb=C_bound(limit, Delta), Eb=E_bound(limit, Delta))
    R["hosp"].append(row); print(row)

full = instrumented_dls(adj, 0, -1, 32)
spread = Counter(len(c["children"]) for c in walk(full) if c["kind"] == "internal")
R["spread"] = {str(k): spread[k] for k in sorted(spread)}
R["spread_total"] = sum(spread.values())
R["mean_calls"] = sum(k * v for k, v in spread.items()) / R["spread_total"]
print("\nrecursive calls made by internal calls at limit 32:", R["spread"],
      "mean %.3f" % R["mean_calls"], "Delta", Delta)
print("python", R["python"], "seed", SEED, "- all assertions passed")
json.dump(R, open("results6.json", "w"))
