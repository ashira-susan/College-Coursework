"""Figures, drawn only from results/*.json (synthetic test data)."""
import json
import matplotlib; matplotlib.use("Agg")
import matplotlib.pyplot as plt

VIOLET, RASP, EMERALD = "#4B2E9E", "#B3245A", "#1E7A52"
plt.rcParams.update({"font.family": ["Liberation Serif"], "font.size": 11, "axes.spines.top": False,
    "axes.spines.right": False, "legend.frameon": False, "axes.titlesize": 12,
    "axes.titleweight": "bold", "axes.titlecolor": VIOLET})
M, A, L = (json.load(open(f"results/{n}.json")) for n in ("main", "analysis", "large"))
rand = [r for r in M["main"] if r["kind"] == "random"]
STYLE = dict(none=("No sensor, shortest", VIOLET, "o"), sensor=("Passage sensor", EMERALD, "s"),
             pair=("Pair merging", RASP, "^"))

def done(ax, fig, name, n=3):
    ax.legend(loc="upper center", bbox_to_anchor=(0.5, -0.2), ncol=n, fontsize=10)
    fig.savefig(f"figures/{name}.png", dpi=220, bbox_inches="tight"); plt.close(fig)

fig, ax = plt.subplots(figsize=(6.5, 2.9))                                   # 1
for key, src, ls in (("none", "none", "-"), ("pair", "pair", "--"), ("sensor", "sensor_worst", "-.")):
    y = A["sizes"][src]; name, c, mk = STYLE[key]; name = name + " (worst branch)" if key == "sensor" else name
    ax.step(range(len(y)), y, where="post", color=c, ls=ls, lw=2, marker=mk, ms=4, label=name)
ax.set_xlabel("Moves made"); ax.set_ylabel("Possible positions"); ax.set_title("How the doubt shrinks (one k = 8 start set)")
done(ax, fig, "fig1_shrink")

fig, ax = plt.subplots(figsize=(6.5, 3.1))                                   # 2
ks = [r["k"] for r in rand]
ax.semilogy(ks, [r["bound"] for r in rand], ":", color=RASP, lw=2, label="Upper bound ΣC(V,i)")
for m in ("none", "sensor"):
    name, c, mk = STYLE[m]
    ax.semilogy(ks, [r[m]["stored"]["median"] for r in rand], mk + "-", color=c, label=name)
ax.set_xticks(ks); ax.set_xlabel("k (possible start junctions)"); ax.set_ylabel("Belief states")
ax.set_title("Belief states stored, V = 64 (median of 30)")
done(ax, fig, "fig2_beliefs")

fig, ax = plt.subplots(figsize=(6.5, 3.1))                                   # 3
for j, m in enumerate(("none", "sensor", "pair")):
    name, c, _ = STYLE[m]
    xs = [i + (j - 1) * 0.27 for i in range(len(rand))]
    y = [r[m]["plan"]["median"] for r in rand]
    err = [[v - r[m]["plan"]["min"] for v, r in zip(y, rand)], [r[m]["plan"]["max"] - v for v, r in zip(y, rand)]]
    ax.bar(xs, y, 0.25, color=c, label=name, hatch=("", "///", "...")[j], edgecolor="white")
    ax.errorbar(xs, y, yerr=err, fmt="none", ecolor="black", capsize=3, lw=1)
ax.set_xticks(range(len(rand))); ax.set_xticklabels([f"k = {r['k']}" for r in rand])
ax.set_ylabel("Plan length (moves)"); ax.set_title("Plan length: median and range, V = 64")
done(ax, fig, "fig3_plan")

fig, ax = plt.subplots(figsize=(6.5, 3.2))                                   # 4
for k, c, mk in ((2, EMERALD, "s"), (4, VIOLET, "o"), (8, RASP, "^")):
    g = [r for r in M["growth"] if r["k"] == k]
    V = [r["V"] for r in g]
    y = [sorted(t["stored"] for t in r["trials"])[2] for r in g]
    ax.loglog(V, y, "-", color=c, label=f"k = {k}, no sensor")
    for v, val, r in zip(V, y, g):
        capped = sum(not t["done"] for t in r["trials"]) >= 3
        ax.loglog(v, val, mk, color=c, mfc="white" if capped else c, ms=8)
    if k == 8:
        ax.loglog(V, [sorted(t["sensor_stored"] for t in r["trials"])[2] for r in g], "--", color=c, label="k = 8, with sensor")
ax.axhline(M["cap"], color="black", lw=0.8, ls=":"); ax.text(33, M["cap"] * 1.25, "cap of 1,000,000 beliefs", fontsize=10)
ax.set_ylim(top=4e6)
ax.set_xticks(V); ax.set_xticklabels([f"{v:,}" for v in V]); ax.minorticks_off()
ax.set_xlabel("Junctions V"); ax.set_ylabel("Median belief states"); ax.set_title("Growth with building size")
done(ax, fig, "fig4_growth", 2)

fig, ax = plt.subplots(figsize=(6.5, 3.0))                                   # 5
for m in ("sensor", "pair"):
    name, c, mk = STYLE[m]
    rows = [r for r in L if r["k"] == 8 and m in r]
    ax.loglog([r["V"] for r in rows], [r[m]["time"] for r in rows], mk + "-", color=c, label=name)
ax.set_xticks([1000, 10000, 100000]); ax.set_xticklabels(["1,000", "10,000", "100,000"]); ax.minorticks_off()
ax.set_xlabel("Junctions V"); ax.set_ylabel("Planning time (s)"); ax.set_title("Planning time at k = 8 (single runs)")
done(ax, fig, "fig5_large")
