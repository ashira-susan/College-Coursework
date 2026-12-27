"""Derives every ratio and fitted exponent quoted in the report from results/*.json."""
import json, math
import numpy as np

R = json.load(open("results/bench.json"))
BIG = json.load(open("results/big.json"))
PRED = json.load(open("results/prediction.json"))

def slope(x, y):
    """least-squares exponent k in y = a * x**k"""
    return round(float(np.polyfit(np.log(x), np.log(y), 1)[0]), 3)

S = R["scale"]
A = {"by_size": {}, "depth": {}, "iddfs": []}
V = [r["V"] for r in S]
for case in ("farthest", "sealed"):
    for algo in ("BFS", "UCS"):
        m = [r["cases"][case][algo] for r in S]
        A["by_size"][f"{algo}_{case}"] = dict(
            slope={k: slope(V, [x[k] for x in m]) for k in ("generated", "frontier", "time", "bytes")},
            per_2E=[round(x["generated"] / (2 * r["E"]), 4) for x, r in zip(m, S)],
            ns_per_exam=[round(1e9 * x["time"] / x["generated"], 1) for x in m],
            frontier_over_V=[round(x["frontier"] / r["V"], 5) for x, r in zip(m, S)],
            frontier_over_sqrtV=[round(x["frontier"] / math.sqrt(r["V"]), 2) for x, r in zip(m, S)],
            bytes_per_node=[round(x["bytes"] / x["stored"], 1) for x in m])

for algo in ("BFS", "UCS", "IDDFS"):
    rows = [r for r in R["depth"] if r["algo"] == algo]
    for name, lo, hi in (("d10_40", 10, 40), ("d40_100", 40, 100)):
        sel = [r for r in rows if lo <= r["d"] <= hi]
        d = [r["d"] for r in sel]
        A["depth"][f"{algo}_{name}"] = {k: slope(d, [r[k] for r in sel]) for k in ("generated", "frontier", "time")}

for r, goal in [(r, c) for r in S[:2] for c in ("farthest", "sealed")] + [(S[2], "farthest")]:
    m = BIG if r["size"] == 100000 else r["cases"][goal]["IDDFS"]
    upper = r["E"] * r["D"] * (r["D"] + 1)
    row = dict(size=r["size"], case=goal, generated=m["generated"], upper=upper,
               of_upper=round(m["generated"] / upper, 4), time=m["time"],
               ns_per_exam=round(1e9 * m["time"] / m["generated"], 1))
    if goal == "sealed":                      # the lower bound applies to unreachable goals
        row.update(lower=r["lower"], over_lower=round(m["generated"] / r["lower"], 2))
    A["iddfs"].append(row)

far = [x for x in A["iddfs"] if x["case"] == "farthest"]
A["iddfs_slope_V"] = slope([S[i]["V"] for i in range(3)], [x["generated"] for x in far])
A["D_slope_V"] = slope(V, [r["D"] for r in S])
A["upper_slope_V"] = slope([S[i]["V"] for i in range(3)], [x["upper"] for x in far])
A["prediction"] = dict(PRED, observed=BIG["generated"], seconds=BIG["time"],
                       vs_low=round(BIG["generated"] / PRED["low"], 3),
                       vs_high=round(BIG["generated"] / PRED["high"], 3))
c = A["iddfs"][-1]["of_upper"]; last = S[3]
g = c * last["E"] * last["D"] * (last["D"] + 1)
A["extrapolation_1M_not_measured"] = dict(c=c, generated=g,
    hours_low=round(g * 130e-9 / 3600, 1), hours_high=round(g * 195e-9 / 3600, 1))
json.dump(A, open("results/analysis.json", "w"), indent=1)
print(json.dumps(A, indent=1))
