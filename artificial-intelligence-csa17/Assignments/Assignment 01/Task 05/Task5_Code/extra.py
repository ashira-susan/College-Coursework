"""Shape study (900 locations) and preprocessing time."""
import json, time, gc, subprocess
from shapes import graph, SHAPES
from search import build_hospital, bfs, ucs, iddfs
rows = []
for name, parent in SHAPES.items():
    adj = graph(900, parent)
    r = [name]
    for fn in (bfs, ucs, iddfs):
        _, st = fn(adj, 0, 900)                     # unreachable ward
        r += [st['gen'], st['front']]
    rows.append(r); print(r)
build = []
for n in (1_000, 10_000, 100_000, 1_000_000):
    gc.collect(); t = time.perf_counter(); adj, _ = build_hospital(n, 42)
    build.append([n, time.perf_counter() - t]); print(build[-1])
json.dump(dict(rows=rows, build=build), open('extra.json', 'w'))
F = 'Liberation Serif'
def dot(name, body):
    subprocess.run(['dot', '-Tpng', '-Gdpi=220', '-o', name], check=True, input=(
        f'graph{{fontname="{F}";node[shape=circle,label="",width=.22,style=filled,color="#1F3864",fillcolor="#9DB4D6"];'
        f'edge[color="#1F3864"];{body}}}').encode())
root = '0[fillcolor="#D9730D",width=.3];'
dot('s_corridor.png', 'rankdir=LR;ranksep=.18;' + root + '0--1--2--3--4--5--6--7;')
dot('s_tree.png', 'ranksep=.3;nodesep=.1;' + root + ''.join(f'{(v-1)//3}--{v};' for v in range(1, 13)))
dot('s_star.png', 'layout=twopi;ranksep=.6;' + root + 'root=0;' + ''.join(f'0--{v};' for v in range(1, 11)))
