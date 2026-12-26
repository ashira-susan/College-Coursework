"""Draw the report figures (run run_tests.py and mutants.py first).
Three colours only, plus black and white."""
import json, matplotlib; matplotlib.use("Agg")
import matplotlib.pyplot as plt
from matplotlib.patches import FancyBboxPatch, Rectangle, Patch
from search import bfs, ucs, hospital, build_adjacency
plt.rcParams.update({"font.family": "Liberation Serif", "font.size": 11})
PLUM, TERRA, OLIVE = "#5E2750", "#B4532A", "#5F6F2E"

def save(f, name):
    f.savefig("figures/" + name, dpi=220, bbox_inches="tight", pad_inches=0.05); plt.close(f)

def fig_pipeline():
    f, ax = plt.subplots(figsize=(6.3, 3.4)); ax.set_xlim(0, 15); ax.set_ylim(-.3, 8); ax.axis("off")
    def box(x, y, t, c, w=3.8, h=1.2, fill=False):
        ax.add_patch(FancyBboxPatch((x-w/2, y-h/2), w, h, boxstyle="round,pad=0.02,rounding_size=0.12",
                     fc=c if fill else "white", ec=c, lw=1.6))
        ax.text(x, y, t, ha="center", va="center", color="white" if fill else "black")
    def arrow(a, b):
        ax.annotate("", b, a, arrowprops=dict(arrowstyle="-|>", lw=1.3, color="black", shrinkA=0, shrinkB=0))
    box(2.2, 7, "Seeded generator\n(synthetic hospital)", PLUM)
    box(7.5, 7, "validate_edges()", PLUM)
    box(12.8, 7, "build_adjacency()", PLUM)
    box(4, 4.2, "BFS, UCS, IDDFS\nin a timed process", TERRA)
    box(11, 4.2, "SciPy reference\nmoves and costs", OLIVE)
    box(7.5, 1.9, "judge(): compare route\nwith reference", PLUM, w=4.6, fill=True)
    box(7.5, .3, "PASS  /  FAIL  /  NOT COMPLETED", PLUM, w=9.4, h=.8)
    arrow((4.1, 7), (5.6, 7)); arrow((9.4, 7), (10.9, 7))
    ax.plot([12.8, 12.8], [6.4, 5.6], color="black", lw=1.3); ax.plot([4, 12.8], [5.6, 5.6], color="black", lw=1.3)
    arrow((4, 5.6), (4, 4.8)); arrow((11, 5.6), (11, 4.8))
    arrow((4, 3.6), (6.2, 2.5)); arrow((11, 3.6), (8.8, 2.5)); arrow((7.5, 1.3), (7.5, .65))
    save(f, "fig1_pipeline.png")

def fig_floor():
    n, E = hospital(1, 1, 10, 10); adj = build_adjacency(n, E)
    xy = lambda v: (v % 10, v // 10)
    b, u = bfs(adj, 0, n-1), ucs(adj, 0, n-1)
    cost = lambda p: sum(dict(adj[a])[c] for a, c in zip(p, p[1:]))
    f, ax = plt.subplots(figsize=(5.2, 5.0)); ax.axis("off"); ax.set_aspect("equal")
    for a, c, _ in E:
        ax.plot(*zip(xy(a), xy(c)), color=OLIVE, lw=1, zorder=1)
    ax.plot(*zip(*map(xy, u)), color=PLUM, lw=7, zorder=2, label=f"UCS: {len(u)-1} moves, {cost(u)} s")
    ax.plot(*zip(*map(xy, b)), color=TERRA, lw=2.6, ls=(0, (3, 1.5)), zorder=3, label=f"BFS: {len(b)-1} moves, {cost(b)} s")
    for v in range(n):
        ax.plot(*xy(v), "o", ms=5, mfc="white", mec=OLIVE, zorder=4)
    ax.text(-.45, 0, "P", ha="right", va="center", fontsize=13, weight="bold")
    ax.text(9.45, 9, "W", ha="left", va="center", fontsize=13, weight="bold")
    ax.legend(loc="upper center", bbox_to_anchor=(.5, -.01), ncol=2, frameon=False)
    save(f, "fig2_floor.png")

def fig_matrix():
    R = json.load(open("results/results.json"))
    cases = [c["case"] for c in R["sizes"][0]["cases"]]
    f, ax = plt.subplots(figsize=(6.4, 3.6)); ax.set_xlim(-4.6, 12.3); ax.set_ylim(len(cases), -2.1); ax.axis("off")
    for i, name in enumerate(cases):
        ax.text(-.2, i+.5, name, ha="right", va="center", fontsize=10)
    for k, S in enumerate(R["sizes"]):
        x0 = k*3.1
        ax.text(x0+1.5, -1.3, f"{S['size']:,}", ha="center", va="center", weight="bold", color=PLUM)
        for j, algo in enumerate(("BFS", "UCS", "IDDFS")):
            ax.text(x0+j+.5, -.45, algo, ha="center", va="center", fontsize=8)
            for i, c in enumerate(S["cases"]):
                st = c["results"][algo]["status"]
                col, t = (OLIVE, "pass") if st == "PASS" else ((TERRA, "limit") if st == "NOT COMPLETED" else (PLUM, "fail"))
                ax.add_patch(Rectangle((x0+j+.04, i+.06), .92, .88, fc=col, ec="none"))
                ax.text(x0+j+.5, i+.5, t, ha="center", va="center", color="white", fontsize=8.5)
    ax.legend(handles=[Patch(color=OLIVE, label="Correct result"), Patch(color=TERRA, label="Stopped at time limit")],
              loc="upper center", bbox_to_anchor=(.6, 0.02), ncol=2, frameon=False)
    save(f, "fig3_matrix.png")

def fig_mutants():
    M = json.load(open("results/mutants.json"))
    f, ax = plt.subplots(figsize=(5.6, 2.4))
    bars = ax.barh([f"{m['algorithm']}: {m['fault']}" for m in M], [m["wrong"] for m in M], color=[PLUM, TERRA, OLIVE, OLIVE], height=.6)
    ax.bar_label(bars, padding=3); ax.invert_yaxis(); ax.set_xlim(0, 330)
    ax.set_xlabel("Wrong answers out of 300 test pairs"); ax.spines[["top", "right"]].set_visible(False)
    save(f, "fig4_mutants.png")

if __name__ == "__main__":
    fig_pipeline(); fig_floor(); fig_matrix(); fig_mutants(); print("figures written")
