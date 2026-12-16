#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1e9 + 7;
using Matrix = vector<vector<long long>>;

Matrix multiply(const Matrix& A, const Matrix& B) {
    int n = A.size();   
    Matrix C(n , vector<long long>(n,0));

    for (int i = 0 ; i < n ; i++) {
        for (int k = 0 ; k < n ; k++) {
            if (A[i][k] == 0) {
                continue;
            }
            for (int j = 0 ; j < n ; j++) {
                C[i][j] = (C[i][j] + A[i][k] * B[k][j]) % MOD;
            }
        }
    }
    return C;
}

Matrix matrix_pow(Matrix A, long long p) {
    int n = A.size();
    Matrix res(n, vector<long long>(n, 0));
    for (int i = 0; i < n; ++i) res[i][i] = 1;
    while (p > 0) {
        if (p & 1) res = multiply(res, A);
        A = multiply(A, A);
        p >>= 1;
    }
    return res;
}

long long output(vector<vector<long long>>& res , long long s, long long x, long long t, long long k1, long long k2) {
    vector<vector<long long>> tmp = matrix_pow(res , k1);
    vector<vector<long long>> res2 = matrix_pow(res , k2);    
    return (tmp[s-1][x-1] * res2[x-1][t-1]) % MOD;
}
int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, Q;
    if (!(cin >> n >> m >> Q)) return 0;

    vector<vector<long long>> adj(n , vector<long long>(n,0));
    for (int i = 0 ; i < m; i++) {
        int a = 0;
        int b = 0;
        cin >> a >> b;
        a--; b--;

        adj[a][b] ++;

    }   

    vector<long long> phat;
    for (int i = 0 ; i < Q; i++) {
        long long s,x,t,k1,k2;
        cin >> s >> x >>t >> k1 >> k2;
        phat.push_back(output(adj, s,x,t,k1,k2));
    }
    
    for (auto i : phat) {
        cout << i << endl;
    }

    return 0;
}