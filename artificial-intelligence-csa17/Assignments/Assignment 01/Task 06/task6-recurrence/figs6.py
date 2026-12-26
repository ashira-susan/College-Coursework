"""Draw the report figures from results6.json (run verify6.py first)."""
import json, matplotlib; matplotlib.use("Agg")
import matplotlib.pyplot as plt
from matplotlib.patches import FancyBboxPatch, Polygon
plt.rcParams.update({"font.family": "Liberation Serif", "font.size": 11})
NAVY, BLUE, ORANGE, GREEN, GREY = "#1F3864", "#2E75B6", "#C55A11", "#548235", "#7F7F7F"
PB, PO, PG, PS = "#DEEBF7", "#FBE5D6", "#E2F0D9", "#F2F2F2"
R = json.load(open("results6.json"))

def canvas(w, h, xl, yl):
    f, ax = plt.subplots(figsize=(w, h)); ax.set_xlim(*xl); ax.set_ylim(*yl); ax.axis("off"); return f, ax
def box(ax, x, y, w, h, text, fc=PB, ec=NAVY, fs=11):
    ax.add_patch(FancyBboxPatch((x-w/2, y-h/2), w, h, boxstyle="round,pad=0.02,rounding_size=0.1", fc=fc, ec=ec, lw=1.3))
    ax.text(x, y, text, ha="center", va="center", fontsize=fs)
def arrow(ax, a, b, c=NAVY):
    ax.annotate("", b, a, arrowprops=dict(arrowstyle="-|>", lw=1.2, color=c, shrinkA=0, shrinkB=0))
def save(f, name):
    f.savefig("figures/" + name, dpi=220, bbox_inches="tight", pad_inches=0.05); plt.close(f)

# 1. one call
f, ax = canvas(6.3, 5.2, (0, 12), (0, 11))
def dia(x, y, w, h, t):
    ax.add_patch(Polygon([(x, y+h/2), (x+w/2, y), (x, y-h/2), (x-w/2, y)], fc=PO, ec=ORANGE, lw=1.3))
    ax.text(x, y, t, ha="center", va="center")
box(ax, 4, 10.4, 4.6, .7, "DLS(s, depth, limit)", fc=NAVY); ax.texts[-1].set_color("white")
dia(4, 9, 3.6, 1.2, "s is the goal?"); dia(4, 7.2, 3.6, 1.2, "n = 0?")
box(ax, 4, 5.6, 4.6, .8, "Take next neighbour t")
dia(4, 3.8, 4.8, 1.5, "depth + 1 < best[t]?")
box(ax, 4, 2.1, 4.6, .8, "Write best[t], parent[t]")
box(ax, 4, .65, 5.2, .8, "Recursive call: size n − 1", fc=PG, ec=GREEN)
box(ax, 9.8, 9, 3.2, .8, "Base case 1\nreturn true", fc=PS, ec=GREY)
box(ax, 9.8, 7.2, 3.2, .8, "Base case 2\nreturn false", fc=PS, ec=GREY)
box(ax, 9.8, 5.6, 3.2, .8, "No neighbour left:\nreturn false", fc=PS, ec=GREY)
for a, b in (((4,10.05),(4,9.6)), ((4,8.4),(4,7.8)), ((4,6.6),(4,6.0)), ((4,5.2),(4,4.55)),
             ((4,3.05),(4,2.5)), ((4,1.7),(4,1.05)), ((5.8,9),(8.2,9)), ((5.8,7.2),(8.2,7.2)), ((6.3,5.6),(8.2,5.6))):
    arrow(ax, a, b)
ax.text(6.6, 9.15, "yes"); ax.text(6.6, 7.35, "yes"); ax.text(4.2, 8.05, "no"); ax.text(4.2, 6.25, "no"); ax.text(4.2, 2.72, "yes")
ax.plot([6.4, 7.2, 7.2], [3.8, 3.8, 5.3], color=ORANGE, lw=1.2); arrow(ax, (7.2, 5.3), (6.3, 5.45), ORANGE)
ax.text(6.6, 3.95, "no: skip")
ax.plot([1.4, .5, .5], [.65, .65, 5.6], color=GREEN, lw=1.2); arrow(ax, (.5, 5.6), (1.7, 5.6), GREEN)
ax.text(.65, 1.2, "if false", color=GREEN)
ax.text(8.2, .65, "if true: return true", color=GREEN, va="center"); arrow(ax, (6.6, .65), (8.1, .65), GREEN)
save(f, "fig1_one_call.png")

# 2. subproblems
f, ax = canvas(6.3, 2.9, (0, 18), (0, 6))
box(ax, 9, 5.3, 3, .8, "T(n)", fc=NAVY); ax.texts[-1].set_color("white")
for j, x in enumerate((3, 9, 15)):
    arrow(ax, (9, 4.9), (x, 3.5)); box(ax, x, 3.1, 2.8, .8, "T(n − 1)", fc=PB)
    for k, dx in enumerate((-1.9, 0, 1.9)):
        arrow(ax, (x, 2.7), (x+dx, 1.4)); box(ax, x+dx, 1.0, 1.7, .7, "T(n − 2)", fc=PG, ec=GREEN, fs=9.5)
ax.text(12.4, 5.3, "own work: c$_0$ + b(c$_1$ + c$_2$)", color=ORANGE, va="center")
ax.text(9, .15, "continues until the size is 0", ha="center", style="italic", color=GREY)
save(f, "fig2_subproblems.png")

# 3. worked recursion tree
ex = R["example"]; pos = {}; leaf = [0]
def place(c, lvl):
    xs = [place(k, lvl+1) for k in c["children"]]
    if not xs:
        x = leaf[0]*2.6; leaf[0] += 1
    else:
        x = sum(xs)/len(xs)
    pos[id(c)] = (x, -lvl*2.1); return x
place(ex, 0)
f, ax = canvas(6.4, 4.4, (-1.5, 9.6), (-7.4, .8))
order = [0]
def draw(c):
    order[0] += 1; x, y = pos[id(c)]
    fc, ec = {"internal": (PB, NAVY), "cutoff": (PS, GREY), "goal": (PG, GREEN)}[c["kind"]]
    box(ax, x, y, 1.9, .8, f"{order[0]}. {c['name']}, n = {c['n']}", fc=fc, ec=ec, fs=10.5)
    if c["rejected"]:
        ax.text(x, y-.62, "skips " + ", ".join(c["rejected"]), ha="center", fontsize=9, color=ORANGE,
                bbox=dict(fc="white", ec="none", pad=.5), zorder=5)
    for k in c["children"]:
        kx, ky = pos[id(k)]
        ax.plot([x, kx], [y-.4, ky+.4], color=GREEN if k["found"] else GREY, lw=2.2 if k["found"] else 1, zorder=0)
        draw(k)
draw(ex)
save(f, "fig3_worked_tree.png")

# 4. calls against limit
h = R["hosp"]; n = [r["n"] for r in h]
f, ax = plt.subplots(figsize=(6, 2.9))
ax.plot(n, [r["Cb"] for r in h], "-s", color=ORANGE, label="Recurrence bound (Δ = 4)")
ax.plot(n, [r["calls"] for r in h], "-o", color=BLUE, label="Measured calls, 1,000-state graph")
ax.set_yscale("log"); ax.set_xticks(n); ax.set_xlabel("Depth limit n"); ax.set_ylabel("Calls (log scale)")
ax.spines[["top", "right"]].set_visible(False); ax.grid(axis="y", alpha=.3); ax.legend(frameon=False)
save(f, "fig4_bound_vs_measured.png")

# 5. recursive calls per call
s = R["spread"]; tot = R["spread_total"]
f, ax = plt.subplots(figsize=(5.4, 2.5))
bars = ax.bar(list(s), [100*v/tot for v in s.values()], color=[GREY, BLUE, GREEN, ORANGE], width=.6)
ax.bar_label(bars, fmt="%.1f%%", padding=2)
ax.set_xlabel("Recursive calls made by one internal call"); ax.set_ylabel("Share of calls (%)")
ax.set_ylim(0, 60); ax.spines[["top", "right"]].set_visible(False)
save(f, "fig5_branching.png")
print("figures written")
