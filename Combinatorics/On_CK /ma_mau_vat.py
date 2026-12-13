Q ,a,b,c,d = map(int , input().split())
MOD = 10 ** 9 + 7
s = a + b + c + d 
x = s - c
y = s - d
z = s - c - d

ket_qua = []
for i in range(1 , Q+1):
    n = int(input())

    res = pow(s, n-1 , MOD) - (pow(x , n - 1 , MOD) + pow(y, n-1 , MOD) - pow(z, n-1, MOD))
    ket_qua.append((b*res) % MOD)

for i in ket_qua:
    print(i)