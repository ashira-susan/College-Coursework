"""Small hand-checkable tests. Run with:  python -m unittest -v test_search"""
import sys, unittest
from search import bfs, ucs, iddfs, small_adj, NAMES, SEED, build_adjacency
from checks import validate_edges, test_graph

ADJ, ID = small_adj()

def names(path):
    return None if path is None else [NAMES[k] for k in path]

def all_simple_paths(adj, s, g, seen=()):
    """Brute force: an answer source that uses no search algorithm from search.py."""
    if s == g:
        yield [s]; return
    for t, _ in adj[s]:
        if t not in seen:
            for rest in all_simple_paths(adj, t, g, seen + (s,)):
                yield [s] + rest

def cost(path):
    return sum(dict(ADJ[a])[b] for a, b in zip(path, path[1:]))

class SmallGraph(unittest.TestCase):
    def test_reachable_goal(self):                      # expected values worked by hand
        P, W = ID["P"], ID["W"]
        self.assertEqual(names(bfs(ADJ, P, W)), ["P", "J2", "J4", "W"])
        self.assertEqual(names(ucs(ADJ, P, W)), ["P", "J1", "J3", "L1", "L2", "W"])
        self.assertEqual(names(iddfs(ADJ, P, W)), ["P", "J2", "J4", "W"])
        self.assertEqual(cost(ucs(ADJ, P, W)), 36)

    def test_unreachable_goal(self):
        for fn in (bfs, ucs, iddfs):
            self.assertIsNone(fn(ADJ, ID["P"], ID["X"]))
            self.assertIsNone(fn(ADJ, ID["X"], ID["P"]))

    def test_start_equals_goal(self):
        for fn in (bfs, ucs, iddfs):
            for k in range(len(NAMES)):
                self.assertEqual(fn(ADJ, k, k), [k])

    def test_every_pair_against_brute_force(self):
        for s in range(len(NAMES)):
            for g in range(len(NAMES)):
                paths = list(all_simple_paths(ADJ, s, g))
                b, u, i = bfs(ADJ, s, g), ucs(ADJ, s, g), iddfs(ADJ, s, g)
                if not paths:
                    self.assertEqual((b, u, i), (None, None, None)); continue
                fewest = min(map(len, paths))
                self.assertEqual((len(b), len(i)), (fewest, fewest))
                self.assertEqual(cost(u), min(map(cost, paths)))

class Robustness(unittest.TestCase):
    def test_same_answer_every_run(self):
        n, edges, adj, *_ = test_graph(1000)
        for fn in (bfs, ucs, iddfs):
            self.assertEqual(fn(adj, 0, 999), fn(adj, 0, 999))

    def test_bad_input_is_rejected(self):
        for bad in ([(0, 9, 5)], [(1, 1, 5)], [(0, 1, 0)], [(0, 1, -2)], [(0, 1, 5), (1, 0, 7)]):
            with self.assertRaises(ValueError):
                validate_edges(3, bad)

    def test_long_corridor(self):                       # 1,500 moves in a straight line
        adj = build_adjacency(1501, [(k, k + 1, 1) for k in range(1500)])
        for fn in (bfs, ucs, iddfs):
            self.assertEqual(len(fn(adj, 0, 1500)) - 1, 1500)

    def test_recursion_limit_failure_mode(self):
        """Documents a known limit: IDDFS needs a call stack as deep as the route."""
        adj = build_adjacency(1501, [(k, k + 1, 1) for k in range(1500)])
        old = sys.getrecursionlimit()
        sys.setrecursionlimit(1000)
        try:
            with self.assertRaises(RecursionError):
                iddfs(adj, 0, 1500)
        finally:
            sys.setrecursionlimit(old)

if __name__ == "__main__":
    unittest.main()
