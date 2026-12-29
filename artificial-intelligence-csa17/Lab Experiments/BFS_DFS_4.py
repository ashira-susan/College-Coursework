
graph = {
    0: [1],
    1: [3],
    2: [1],
    3: [2, 4],
    4: [5],
    5: [7],
    6: [4],
    7: [6]
}

visited = []
queue = [0]

while queue:
    node = queue.pop(0)

    if node not in visited:
        visited.append(node)

        for neighbour in graph[node]:
            if neighbour not in visited and neighbour not in queue:
                queue.append(neighbour)

print("BFS:", visited)

visited = []
stack = [0]

while stack:
    node = stack.pop()

    if node not in visited:
        visited.append(node)

        for neighbour in graph[node]:
            if neighbour not in visited:
                stack.append(neighbour)

print("DFS:", visited)
