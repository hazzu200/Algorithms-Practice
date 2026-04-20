def solve():
    n = int(input())
    s = str(input())
    l = 0
    p = []
    for i in range(n):
        p.append(i + 1)
    while l < n:
        if s[l] == "1":
            l += 1
            continue
        r = l
        while r + 1 < n and s[r + 1] == "0":
            r += 1
        if r - l + 1 == 1:
            print("NO")
            return
        ok = 1
        for i in range(l, r):
            p[i] = i + 2
        p[r] = l + 1
        l = r + 1
    print("YES")
    for i in range(n):
        print(p[i], end=" ")
    print()
    return


t = int(input())
for _ in range(t):
    solve()