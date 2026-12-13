#include <iostream>
#include <cmath>
#include <vector>
using namespace std;
#define MOD 10^9 + 7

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

    vector<int> u;
    for (int i = 0 ; i < k ; i++) {
        int a = 0 ;
        cin >> a;
        u.push_back(a);
    }

    
}