graph = {
    1: [2, 7],
    2: [1, 3, 6],
    3: [2, 4, 5],
    4: [3],
    5: [3],
    6: [2],
    7: [1, 8, 10],
    8: [7, 9],
    9: [8],
    10: [7]
}

visited = []
queue = [1]

while queue:
    node = queue.pop(0)

    if node not in visited:
        visited.append(node)

        for neighbor in graph[node]:
            if neighbor not in visited and neighbor not in queue:
                queue.append(neighbor)

print("BFS:", visited)


visited = []
stack = [1]

while stack:
    node = stack.pop()

    if node not in visited:
        visited.append(node)

        for neighbor in reversed(graph[node]):
            if neighbor not in visited:
                stack.append(neighbor)

print("DFS:", visited)
