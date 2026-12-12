import math

w, h, s = map(int, input().split())
n = int(input())

trees = []
for _ in range(n):
    x, y = map(int, input().split())
    trees.append((x, y))

trees.sort(key=lambda t: (t[0] // s, t[1] if (t[0] // s) % 2 == 0 else -t[1], t[0]))

total_dist = 0.0
for i in range(n - 1):
    x1, y1 = trees[i]
    x2, y2 = trees[i + 1]
    total_dist += math.hypot(x2 - x1, y2 - y1)

print(total_dist)
