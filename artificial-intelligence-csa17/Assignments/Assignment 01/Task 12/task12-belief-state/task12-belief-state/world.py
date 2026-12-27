"""Direction-labelled view of the SYNTHETIC hospital: what a robot that is lost can still command."""
import random
from search import hospital, build_adjacency, SEED

ACTIONS = "NESWUD"

class World:
    def __init__(self, blocks, floors, w, h, seed=SEED):
        n, edges = hospital(blocks, floors, w, h, seed)
        self.n, self.edges, self.dock = n, edges, 0          # pharmacy dock = junction 0
        self.adj = build_adjacency(n, edges)
        self.move = [list(range(n)) for _ in ACTIONS]              # no passage: the robot stays put
        self.time = [[0] * n for _ in ACTIONS]
        self.walls = [0] * n                                 # 6-bit mask of open passages
        where = lambda i: (i // (floors * w * h), i // (w * h) % floors, i // w % h, i % w)
        for u, v, c in edges:
            (b1, f1, y1, x1), (b2, f2, y2, x2) = where(u), where(v)
            a = "U" if f2 != f1 else "E" if (b2 != b1 or x2 != x1) else "S"
            for s, t, d in ((u, v, a), (v, u, {"U": "D", "E": "W", "S": "N"}[a])):
                k = ACTIONS.index(d)
                assert self.move[k][s] == s, "two passages share one direction"
                self.move[k][s], self.time[k][s] = t, c
                self.walls[s] |= 1 << k

    def step(self, belief, a):
        m = self.move[a]
        return frozenset([m[s] for s in belief])

    def split(self, belief):
        """group a belief by what the local passage sensor would read"""
        groups = {}
        for s in belief:
            groups.setdefault(self.walls[s], []).append(s)
        return [frozenset(g) for g in groups.values()]
