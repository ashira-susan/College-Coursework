"""Derived values quoted in the report (synthetic data)."""
import json, statistics as st, time
from experiment import *
from world import ACTIONS

M = json.load(open("results/main.json"))
A = {}
W = World(*GRAPHS[64])
ts = []
for _ in range(RUNS):
    t = time.perf_counter(); World(*GRAPHS[64]); ts.append(time.perf_counter() - t)
A["build_64_seconds"] = st.mean(ts)
A["ratios"] = []
for row in M["main"]:
    T = row["trials"]
    A["ratios"].append(dict(kind=row["kind"], k=row["k"],
        pair_over_best=round(st.mean(x["pair"]["plan"] / x["none"]["plan"] for x in T if x["none"]["plan"]), 2),
        sensor_shorter=sum(x["sensor"]["plan"] < x["none"]["plan"] for x in T),
        sensor_equal=sum(x["sensor"]["plan"] == x["none"]["plan"] for x in T),
        sensor_longer=sum(x["sensor"]["plan"] > x["none"]["plan"] for x in T)))

def trace(b, plan):
    out = [sorted(b)]
    for a in plan:
        b = W.step(b, a); out.append(sorted(b))
    return out

def where(s):
    b, f, y, x = s // 32, s // 16 % 2, s // 4 % 4, s % 4
    return f"B{b+1} F{f} ({x},{y})"

# worked example: first random k=2 start set whose shortest plan has 5 to 7 moves
for b in beliefs(W, 2, TRIALS):
    plan = conformant_bfs(W, b)[0]
    if 5 <= len(plan) <= 7:
        break
A["example"] = dict(plan="".join(ACTIONS[a] for a in plan),
                    beliefs=[[where(s) for s in x] for x in trace(b, plan)])
# belief size along the plans for one k = 8 start set (the first random one)
b = beliefs(W, 8, 1)[0]
A["sizes"] = dict(none=[len(x) for x in trace(b, conformant_bfs(W, b)[0])],
                  pair=[len(x) for x in trace(b, pair_merge(W, b)[0])])
c = contingent(W, b)
paths = []
for s in b:
    bel = next(g for g in W.split(b) if s in g); sizes = [len(b), len(bel)]
    while bel != frozenset([W.dock]):
        a = c["policy"][bel]; s = W.move[a][s]
        bel = next(g for g in W.split(W.step(bel, a)) if s in g); sizes.append(len(bel))
    paths.append(sizes)
A["sizes"]["sensor_first_reading"] = [p[1] for p in paths]
A["sizes"]["sensor_worst"] = [len(b)] + [max(p[min(i, len(p) - 1)] for p in paths)
                                         for i in range(1, max(map(len, paths)))]
json.dump(A, open("results/analysis.json", "w"), indent=1)
print(json.dumps(A))
