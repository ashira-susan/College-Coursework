"""Independent checks. python -m unittest -v test_belief"""
import itertools, unittest
from collections import deque
from world import World
from belief import *
from experiment import beliefs, run_plan, Ring

W32, W64 = World(1, 2, 4, 4), World(2, 2, 4, 4)

def distance(W, s):
    d, q = {s: 0}, deque([s])
    while q:
        x = q.popleft()
        for t, _ in W.adj[x]:
            if t not in d:
                d[t] = d[x] + 1; q.append(t)
    return d[W.dock]

class Checks(unittest.TestCase):
    def test_k1_is_the_original_problem(self):
        for s in range(W64.n):
            self.assertEqual(len(conformant_bfs(W64, frozenset([s]))[0]), distance(W64, s))

    def test_shortest_by_exhaustive_words(self):
        tried = 0
        for b in beliefs(W32, 4, 10, tag=9):
            n = len(conformant_bfs(W32, b)[0])
            if n > 7:
                continue
            for m in range(n):                       # no shorter command word works
                for word in itertools.product(range(6), repeat=m):
                    self.assertFalse(all(run_plan(W32, s, word)[0] == W32.dock for s in b))
            tried += 1
        self.assertGreater(tried, 0)

    def test_backward_labelling_matches_recursive_search(self):
        for W in (W32, W64):
            for k in (2, 4, 8):
                for kind in ("random", "same"):
                    for b in beliefs(W, k, 3, kind, tag=7):
                        self.assertEqual(contingent(W, b)["depth"], andor_idd(W, b))

    def test_no_plan_is_reported(self):
        self.assertIsNone(conformant_bfs(Ring(), frozenset([1, 3]))[0])
        self.assertIsNone(pair_merge(Ring(), frozenset([1, 3]))[0])
        self.assertFalse(contingent(Ring(), frozenset([1, 3]))["solvable"])

if __name__ == "__main__":
    unittest.main()
