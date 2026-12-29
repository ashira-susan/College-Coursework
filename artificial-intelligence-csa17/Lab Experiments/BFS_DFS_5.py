
graph = {
    'A': ['B', 'C'],
    'B': ['A', 'D', 'E'],
    'C': ['A', 'F', 'G'],
    'D': ['B'],
    'E': ['B'],
    'F': ['C'],
    'G': ['C']
}

visited = []
queue = ['A']

while queue:
    node = queue.pop(0)

    if node not in visited:
        visited.append(node)

        for neighbor in graph[node]:
            if neighbor not in visited and neighbor not in queue:
                queue.append(neighbor)

print("BFS:", visited)

visited = []
stack = ['A']

while stack:
    node = stack.pop()

    if node not in visited:
        visited.append(node)

        for neighbor in reversed(graph[node]):
            if neighbor not in visited:
                stack.append(neighbor)

print("DFS:", visited)
