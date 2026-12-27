"""Figures for the report, drawn only from results/*.json (synthetic test data)."""
import json, math
import matplotlib; matplotlib.use("Agg")
import matplotlib.pyplot as plt

TEAL, AMBER, SLATE = "#0F5C63", "#C7801C", "#5B6770"
plt.rcParams.update({"font.family": ["Liberation Serif"], "font.size": 11,
    "axes.spines.top": False, "axes.spines.right": False, "legend.frameon": False,
    "axes.titlesize": 12, "axes.titleweight": "bold", "axes.titlecolor": TEAL})
R = json.load(open("results/bench.json")); BIG = json.load(open("results/big.json"))
S = R["scale"]; V = [r["V"] for r in S]

def get(case, algo, key): return [r["cases"][case][algo][key] for r in S]

def save(fig, name):
    fig.savefig(f"figures/{name}.png", dpi=220, bbox_inches="tight"); plt.close(fig)

def below(ax, n=2):
    ax.legend(loc="upper center", bbox_to_anchor=(0.5, -0.19), ncol=n, fontsize=10)

# 1. generated nodes against V
fig, ax = plt.subplots(figsize=(6.5, 3.5))
ax.loglog(V, [2 * r["E"] for r in S], "--", color=SLATE, lw=1.2, label="Bound 2E (BFS, UCS)")
ax.loglog(V, get("farthest", "BFS", "generated"), "o", color=TEAL, ms=9, mfc="white", mew=2, label="BFS observed")
ax.loglog(V, get("farthest", "UCS", "generated"), "x", color=AMBER, ms=7, mew=2, label="UCS observed")
ax.loglog(V[:3], [r["E"] * r["D"] * (r["D"] + 1) for r in S[:3]], ":", color=SLATE, lw=1.8, label="Bound E·D(D+1) (IDDFS)")
ax.loglog(V[:3], [S[0]["cases"]["farthest"]["IDDFS"]["generated"], S[1]["cases"]["farthest"]["IDDFS"]["generated"], BIG["generated"]],
          "s-", color=SLATE, ms=7, label="IDDFS observed")
ax.set_xlabel("States V"); ax.set_ylabel("Successor examinations"); ax.set_title("Nodes generated, farthest ward")
below(ax, 3); save(fig, "fig1_generated")

# 2. frontier against V
fig, ax = plt.subplots(figsize=(6.5, 3.4))
ax.loglog(V, V, "--", color=SLATE, lw=1.2, label="Slope of V (worst case)")
ax.loglog(V, [1.8 * math.sqrt(v) for v in V], ":", color=SLATE, lw=1.8, label="Slope of √V")
ax.loglog(V, get("farthest", "BFS", "frontier"), "o-", color=TEAL, label="BFS peak queue")
ax.loglog(V, get("farthest", "UCS", "frontier"), "^-", color=AMBER, label="UCS peak heap")
ax.set_xlabel("States V"); ax.set_ylabel("Peak frontier entries"); ax.set_title("Frontier growth, farthest ward")
below(ax, 2); save(fig, "fig2_frontier")

# 3. depth sweep
fig, ax = plt.subplots(figsize=(6.5, 3.4))
for algo, mk, c in (("IDDFS", "s", SLATE), ("BFS", "o", TEAL), ("UCS", "^", AMBER)):
    rows = [r for r in R["depth"] if r["algo"] == algo]
    ax.loglog([r["d"] for r in rows], [r["generated"] for r in rows], mk + "-", color=c, label=algo)
ax.set_xticks([10, 20, 30, 40, 60, 80, 100]); ax.set_xticklabels(["10", "20", "30", "40", "60", "80", "100"]); ax.minorticks_off()
ax.set_xlabel("Goal depth d (moves), largest graph"); ax.set_ylabel("Successor examinations"); ax.set_title("Growth with solution depth")
below(ax, 3); save(fig, "fig3_depth")

# 4. time per examination
fig, ax = plt.subplots(figsize=(6.5, 3.1))
for algo, mk, c in (("BFS", "o", TEAL), ("UCS", "^", AMBER)):
    ax.semilogx(V, [1e9 * t / g for t, g in zip(get("sealed", algo, "time"), get("sealed", algo, "generated"))], mk + "-", color=c, label=algo)
base = 1e9 * get("sealed", "UCS", "time")[0] / get("sealed", "UCS", "generated")[0]
ax.semilogx(V, [base * math.log(v) / math.log(V[0]) for v in V], ":", color=SLATE, lw=1.8, label="UCS first point × log V")
ax.set_ylim(0, 620); ax.set_xlabel("States V"); ax.set_ylabel("Nanoseconds per examination"); ax.set_title("Cost of one unit of work, sealed ward")
below(ax, 3); save(fig, "fig4_unitcost")

# 5. peak memory
fig, ax = plt.subplots(figsize=(6.5, 3.1))
for algo, mk, c, n in (("UCS", "^", AMBER, 4), ("IDDFS", "s", SLATE, 2), ("BFS", "o", TEAL, 4)):
    ax.loglog(V[:n], [r["cases"]["farthest"][algo]["bytes"] / 1024 for r in S[:n]], mk + "-", color=c, label=algo)
ax.set_xlabel("States V"); ax.set_ylabel("Peak traced memory (KiB)"); ax.set_title("Measured memory, farthest ward")
below(ax, 3); save(fig, "fig5_memory")
