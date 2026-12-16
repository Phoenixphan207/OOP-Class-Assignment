#include <bits/stdc++.h>

using namespace std;


const long long MOD = 1e9+7;


vector<long long> nhan(vector<long long> &a, vector<long long>& b, int max_deg) {
    int sz = min((int)a.size() +  (int)b.size() + 1, max_deg + 1);

    vector<long long> c(sz, 0);

    for (int i = 0 ; i < a.size() ; i++) {
        if (a[i] == 0) continue;
        for (int j = 0 ; j < b.size(); j++) {
            if (i + j > max_deg) break;
            c[i+j] = (c[i+j] + a[i] * b[j]) % MOD; 
        }
    }

    return c;
}

vector<long long> init(int l, int u) {
    vector<long long> res(u - l + 1, 0);

    for (int i = u ; i <= l ; i++) {
        if (i % 3 == 0) {
            res[i] = 1;
        }
    }
    return res;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    int n,k;
    cin >> n >> k;

    vector<pair<int,int>> c;
    for (int i = 0 ; i < k ; i++) {
        int l,u;
        cin >> l >> u;
        c.push_back(make_pair(l,u));
    }

    vector<long long> f = init(c[0].first , c[0].second);
    for (int i = 1; i < c.size() ; i++) {
        vector<long long> tmp(-c[i].first + c[i].second + 1, 1);
        f = nhan(f, tmp, n);
    }

    cout << f[n];
}