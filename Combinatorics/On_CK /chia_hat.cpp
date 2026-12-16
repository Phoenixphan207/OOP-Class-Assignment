#include <iostream>
#include <cmath>
#include <vector>
using namespace std;
const long long MOD = 1e9+7;

vector<long long> nhan(vector<long long>& a, vector<long long>& b, int max_deg) {
    int sz = min((int)a.size() + (int)b.size() + 1, max_deg + 1);

    vector<long long> c(sz, 0);

    for (int i = 0 ; i < a.size() ; i++) {
        if (a[i] == 0) continue;
        for (int j = 0; j < b.size() ; j++) {
            if (i + j > max_deg) break;
            c[i+j] = (c[i+j] + a[i]*b[j]) % MOD;
        }
    }
    return c;
}

int main() {
    int n,k,l;
    cin >> n >> k >> l;

    if (n < 1LL * k * l) {
        cout << 0 ;
        return 0;
    }
    vector<int> u;
    for (int i = 0 ; i < k ; i++) {
        int a = 0 ;
        cin >> a;
        if (a < l) {
            cout << 0;
            return 0;
        } 
        u.push_back(a- l + 1);
    }

    vector<long long> f(u[0] , 1);
    for (int i = 1 ; i < u.size() ; i++) {
        vector<long long> tmp(u[i] , 1);
        f = nhan(f, tmp , n - k*l);
    }
    cout << f[n - k*l] % MOD;

    
}