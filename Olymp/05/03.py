word = input()
n = int(input())

d = {}
for _ in range(n):
    k = input()
    v = input()
    d[k] = v

for i in range(1, len(word)):
    part1 = word[:i]
    part2 = word[i:]
    
    if part1 in d and part2 in d:
        print(d[part1] + d[part2])
        break
