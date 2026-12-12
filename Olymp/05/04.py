n, m = map(int, input().split())

a = []
for _ in range(n):
    a.append(list(map(int, input().split())))

for j in range(m):
    for i in range(n):
        print(a[i][j], end=" ")
    print()
