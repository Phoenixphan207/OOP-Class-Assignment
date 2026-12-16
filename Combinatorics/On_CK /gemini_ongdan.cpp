// Một hệ thống viễn thông gồm $n$ trạm phát sóng được đánh số từ $1$ đến $n$, và $m$ kênh truyền một chiều nối giữa các trạm. Hai trạm có thể được nối bởi nhiều kênh truyền song song riêng biệt, và có thể tồn tại kênh truyền nối một trạm với chính nó.Một gói tin xuất phát từ trạm $s$, cứ mỗi giây có thể thực hiện một trong hai hành động sau:Di chuyển dọc theo một kênh truyền một chiều đi ra từ trạm hiện tại sang trạm kế tiếp.Đứng yên tại trạm hiện tại để chờ (tính là $1$ giây).Hai kịch bản di chuyển trong đúng $k$ giây được gọi là khác nhau nếu tồn tại ít nhất một giây mà hành động của gói tin (đứng yên hoặc chọn kênh truyền đi tiếp) là khác nhau. Khi $k = 0$, chỉ có duy nhất $1$ kịch bản để gói tin ở tại chính trạm xuất phát, và $0$ kịch bản để tới trạm khác.Yêu cầu: Cho $Q$ truy vấn, mỗi truy vấn gồm bộ ba số nguyên $(s, t, k)$, hãy đếm số kịch bản để gói tin bắt đầu từ trạm $s$ và có mặt tại trạm $t$ sau tối đa $k$ giây (tức là tổng thời gian di chuyển là $0, 1, 2, \dots, k$ giây).



#include <iostream>
#include <vector>

const long long MOD = 1e9 + 7;

using namespace std;

vector<vector<long long>> nhan(vector<vector<long long>>& a, vector<vector<long long>> &b) {
    int n = a.size();
    vector<vector<long long>> c(n , vector<long long>(n , 0));

    for (int i = 0 ; i < n ; i++) {
        for (int k = 0 ; k < n ; k++ ) {
            if (a[i][k] == 0) continue;
            for (int j = 0 ; j < n ; j++) {
                c[i][j] = (c[i][j] + a[i][k] * b[k][j]) % MOD;
            }
        }
    }
    return c;
}

vector<vector<long long>> pow_matrix(vector<vector<long long>> & a , long long p) {
    int n = a.size();
    if (p == 1) return a;

    vector<vector<long long>> res(n , vector<long long>(n,0));
    for (int i = 0 ; i < n ; i++) {
        res[i][i] = 1;
    }

    while (p > 0) {
        if (p & 1) res = nhan(a, res);
        a = nhan(a,a);
        p >>= 1;
    }
    return res;
}

int main() {
    int n, m, Q;
    cin >> n >> m >> Q;

    vector<vector<long long>> res(n, vector<long long>(n, 0));
    for (int i = 0 ; i < n ; i++) {
        res[i][i] = 1;
    }
    for (int i = 0 ; i < m ; i++) {
        int a , b;
        cin >> a >> b;
        a--;
        b--;
        res[a][b] ++;
    }

    vector<vector<long long>> tmp = res;
    vector<long long> phat;

    for (int i = 0 ; i < Q; i++) {
        int s,t;
        long long k;
        cin >> s >> t >> k;
        res = pow_matrix(res , k);
        phat.push_back(res[s-1][t-1]);
        res = tmp;
    }

    for (auto i : phat) {
        cout << i << endl;
    }
}