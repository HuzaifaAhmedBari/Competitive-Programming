n = int(input())
a = list(map(int,input().split()))

sum = 0
ans = 0
for i in range(n):
    sum+=a[i]
    if(sum<0):
        ans+=abs(sum)
    sum = max(sum,0)
sum = ans
for i in range(n):
    sum+=a[i]
print(sum)