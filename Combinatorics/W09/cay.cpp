#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>

using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n, m, r;
    if (!(cin >> n >> m >> r)) return 0;

    if (m != n - 1) {
        cout << -1 << "\n";
        return 0;
    }

    vector<vector<int>> adj(n + 1);
    for (int i = 0; i < m; ++i) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    vector<int> depth(n + 1, -1);
    queue<int> q;

    depth[r] = 0;
    q.push(r);
    int visited_count = 0;
    int h = 0;

    while (!q.empty()) {
        int u = q.front();
        q.pop();
        visited_count++;
        h = max(h, depth[u]);

        for (int v : adj[u]) {
            if (depth[v] == -1) {
                depth[v] = depth[u] + 1;
                q.push(v);
            }
        }
    }

    if (visited_count < n) {
        cout << -1 << "\n";
        return 0;
    }

    int L = 0;
    int M = 0;
    int first_deg = -1;
    int x = 1;
    int y = 1;

    for (int v = 1; v <= n; ++v) {
        int children = (v == r) ? (int)adj[v].size() : (int)adj[v].size() - 1;
        M = max(M, children);

        if (children == 0) {
            L++;
            if (depth[v] < h - 1) {
                y = 0;
            }
        } else {
            if (first_deg == -1) {
                first_deg = children;
            } else if (children != first_deg) {
                x = 0;
            }
        }
    }

    cout << h << " " << L << " " << M << " " << x << " " << y << "\n";

    return 0;
}