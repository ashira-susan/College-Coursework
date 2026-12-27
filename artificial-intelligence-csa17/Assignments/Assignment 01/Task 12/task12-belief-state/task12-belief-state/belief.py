"""Searches for a robot that only knows it is at one of k junctions.

conformant_bfs : no sensor, shortest command sequence (BFS over belief states)
contingent     : passage sensor, shortest worst-case conditional plan (AND-OR, backward)
andor_idd      : the same problem solved recursively by iterative deepening (cross-check)
pair_merge     : no sensor, polynomial-time plan that is not necessarily shortest"""
from collections import deque
from search import bfs

class CapReached(Exception): pass

# ---------- no sensor ----------
def path_commands(parent, b):
    plan = []
    while parent[b] is not None:
        b, a = parent[b]
        plan.append(a)
    return plan[::-1]

def conformant_bfs(W, b0, cap=1_000_000):
    """returns (plan or None, beliefs stored, successors generated)"""
    goal = frozenset([W.dock])
    if b0 == goal:
        return [], 1, 0
    parent, q, gen = {b0: None}, deque([b0]), 0
    while q:
        b = q.popleft()
        for a in range(6):
            c = W.step(b, a); gen += 1
            if c not in parent:
                parent[c] = (b, a)
                if c == goal:
                    return path_commands(parent, c), len(parent), gen
                if len(parent) >= cap:
                    raise CapReached
                q.append(c)
    return None, len(parent), gen

# ---------- with a local passage sensor ----------
def contingent(W, b0, cap=1_000_000):
    """Expand every reachable belief, then label them backwards from the dock.
    value[b] = fewest moves that guarantee docking from b; policy[b] = command."""
    goal = frozenset([W.dock])
    roots = W.split(b0)
    seen, q, gen = set(roots), deque(roots), 0
    preds, waiting = {}, {}
    while q:
        b = q.popleft()
        if b == goal:
            continue
        for a in range(6):
            children = W.split(W.step(b, a))
            waiting[b, a] = len(children)
            for c in children:
                gen += 1
                preds.setdefault(c, []).append((b, a))
                if c not in seen:
                    if len(seen) >= cap:
                        raise CapReached
                    seen.add(c); q.append(c)
    value, policy = {goal: 0}, {}
    solved = deque([goal])
    while solved:
        c = solved.popleft()
        for b, a in preds.get(c, ()):
            waiting[b, a] -= 1
            if waiting[b, a] == 0 and b not in value:
                value[b], policy[b] = value[c] + 1, a
                solved.append(b)
    ok = all(r in value for r in roots)
    return dict(solvable=ok, depth=max(value[r] for r in roots) if ok else None,
                policy=policy, stored=len(seen), generated=gen)

def andor_idd(W, b0, max_depth=200):
    goal = frozenset([W.dock])
    def solve(b, left, memo):
        if b == goal:
            return True
        if left == 0 or memo.get(b, -1) >= left:     # already failed with this much depth
            return False
        for a in range(6):
            if all(solve(c, left - 1, memo) for c in W.split(W.step(b, a))):
                return True
        memo[b] = left
        return False
    for limit in range(max_depth + 1):
        memo = {}
        if all(solve(r, limit, memo) for r in W.split(b0)):
            return limit
    return None

# ---------- polynomial redesign: merge two possibilities at a time ----------
def merge_word(W, p, q):
    """shortest command sequence after which positions p and q coincide (BFS on pairs)"""
    start = (p, q) if p < q else (q, p)
    parent, frontier = {start: None}, deque([start])
    m = W.move
    while frontier:
        pair = frontier.popleft()
        x, y = pair
        for a in range(6):
            u, v = m[a][x], m[a][y]
            nxt = (u, v) if u <= v else (v, u)
            if nxt not in parent:
                parent[nxt] = (pair, a)
                if u == v:
                    return path_commands(parent, nxt), len(parent)
                frontier.append(nxt)
    return None, len(parent)

def pair_merge(W, b0):
    """returns (plan or None, pair states stored)"""
    b, plan, stored = set(b0), [], 0
    while len(b) > 1:
        p, q = sorted(b)[:2]
        word, seen = merge_word(W, p, q)
        stored += seen
        if word is None:
            return None, stored                   # this pair can never be merged: no sensorless plan
        for a in word:
            b = W.step(b, a)
        plan += word
    # one possibility left: the ORIGINAL route search, unchanged
    route = bfs(W.adj, next(iter(b)), W.dock)
    plan += [next(a for a in range(6) if W.move[a][s] == t) for s, t in zip(route, route[1:])]
    return plan, stored

# ---------- execution (used to verify every plan) ----------
def run_plan(W, s, plan):
    moves = seconds = 0
    for a in plan:
        seconds += W.time[a][s]; s = W.move[a][s]; moves += 1
    return s, moves, seconds

def run_policy(W, s, b0, policy, limit=100_000):
    """robot truly at s: sense, narrow the belief, follow the conditional plan"""
    b = next(g for g in W.split(b0) if s in g)
    moves = seconds = 0
    while b != frozenset([W.dock]):
        a = policy[b]
        seconds += W.time[a][s]; s = W.move[a][s]; moves += 1
        b = next(g for g in W.split(W.step(b, a)) if s in g)
        assert moves <= limit
    return s, moves, seconds
