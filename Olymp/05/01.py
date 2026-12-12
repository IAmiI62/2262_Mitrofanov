n, m = map(int, input().split())
a = list(map(float, input().split()))

for _ in range(m):
    b = []
    b.append((2 * a[0] + a[1]) / 3)
    
    for i in range(1, n - 1):
        b.append((a[i - 1] + a[i] + a[i + 1]) / 3)
        
    b.append((2 * a[-1] + a[-2]) / 3)
    
    a = b

print(*a)
