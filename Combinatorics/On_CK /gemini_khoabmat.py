import math

MOD = 10**9 + 7

Q,a,b,c,d = map(int, input().split()) 


res = []
s = a + b + c + d
x = s-a
y = s-b
z = s-c
t = s-d
for _ in range(0,Q): 
    n = int(input())

    def result(n , s):
        if (n == 1):
            return 0

        res = 0

        res = pow(s - a, 2 , MOD) * pow(s, n-2, MOD) - (pow(s-a-b , 2 , MOD) * pow(s - b, n-2, MOD) + pow(s-a-d, 2, MOD) * pow(s -d , n-2, MOD) - pow(c,2,MOD)*pow(a+b, n-2, MOD))
        return res % MOD

    res.append(result(n,s))

for i in res:
    print(i)