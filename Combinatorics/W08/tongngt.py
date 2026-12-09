import sys

def solve():
    input_data = sys.stdin.read().split()
    if not input_data:
        return

    n = int(input_data[0])
    q = int(input_data[1])
    queries = [int(x) for x in input_data[2 : 2 + q]]

    max_sum = 2 * n

    is_prime = bytearray([1]) * (max_sum + 1)
    is_prime[0] = 0
    if max_sum >= 1:
        is_prime[1] = 0

    for i in range(2, int(max_sum ** 0.5) + 1):
        if is_prime[i]:
            is_prime[i*i : max_sum + 1 : i] = bytearray(len(range(i*i, max_sum + 1, i)))

    cnt = [0] * (max_sum + 1)
    curr = 0
    for i in range(1, max_sum + 1):
        if is_prime[i]:
            curr += 1
        cnt[i] = curr

    def get_degree(v):
        deg = cnt[v + n] - cnt[v]
        if v == 1:
            deg -= 1
        return deg

    total_deg = sum(get_degree(v) for v in range(1, n + 1))
    out = [str(total_deg // 2)]

    for v in queries:
        out.append(str(get_degree(v)))

    sys.stdout.write('\n'.join(out) + '\n')

if __name__ == '__main__':
    solve()