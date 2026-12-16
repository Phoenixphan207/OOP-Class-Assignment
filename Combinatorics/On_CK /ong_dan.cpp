#include <iostream>
#include <vector>
const long long MOD = 1e9 + 7;
using namespace std;

using Matrix = vector<vector<long long>>;

Matrix multiply(const Matrix& A, const Matrix& B) {
    int n = A.size();
    Matrix C(n, vector<long long>(n, 0));

    for (int i = 0; i < n; ++i) {
        for (int k = 0; k < n; ++k) {
            if (A[i][k] == 0) continue; 
            for (int j = 0; j < n; ++j) {
                C[i][j] = (C[i][j] + A[i][k] * B[k][j]) % MOD;
            }
        }
    }
    return C;
}

Matrix matrix_pow(Matrix A, long long p) {
    int n = A.size();
    if (p == 1) return A;

    Matrix res(n, vector<long long>(n, 0));
    for (int i = 0; i < n; ++i) res[i][i] = 1;

    while (p > 0) {
        if (p & 1) res = multiply(res, A);
        A = multiply(A, A);
        p >>= 1;
    }
    return res;
}



int main() {
    int n, m, Q;
    cin >> n >> m >> Q;

    vector<vector<long long>> res(n, vector<long long>(n, 0));
    for (int i = 0 ; i < m ; i++) {
        int a , b;
        cin >> a >> b;
        a--;
        b--;
        res[a][b] ++;
        res[b][a] ++;
    }

    vector<vector<long long>> tmp = res;
    vector<long long> phat;

    for (int i = 0 ; i < Q; i++) {
        int s,t;
        long long k;
        cin >> s >> t >> k;
        res = matrix_pow(res , k);
        phat.push_back(res[s-1][t-1]);
        res = tmp;
    }
    
    for (auto i : phat) {
        cout << i << endl;
    }
}