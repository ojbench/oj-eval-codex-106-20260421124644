#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n; long long k;
    if (!(cin >> n >> k)) return 0;
    vector<vector<int>> g(n + 1);
    for (int i = 0; i < n - 1; ++i) {
        int a, b; cin >> a >> b;
        g[a].push_back(b);
        g[b].push_back(a);
    }

    vector<int> parent(n + 1, 0);
    vector<int> order; order.reserve(n);

    // BFS to establish parent relationships and traversal order
    queue<int> q;
    parent[1] = -1;
    q.push(1);
    while (!q.empty()) {
        int u = q.front(); q.pop();
        order.push_back(u);
        for (int v : g[u]) {
            if (parent[v] == 0 && v != 1) {
                parent[v] = u;
                q.push(v);
            }
        }
    }

    if ((int)order.size() != n) {
        cout << "None\n";
        return 0;
    }

    vector<int> sz(n + 1, 1);
    for (int i = (int)order.size() - 1; i >= 0; --i) {
        int u = order[i];
        if (parent[u] > 0) sz[parent[u]] += sz[u];
    }

    vector<int> good; good.reserve(n);
    for (int u = 1; u <= n; ++u) {
        long long maxComp = 0;
        long long upSize = (long long)n - sz[u];
        if (upSize > maxComp) maxComp = upSize;
        for (int v : g[u]) {
            if (parent[v] == u) {
                if (sz[v] > maxComp) maxComp = sz[v];
            }
        }
        if (maxComp <= k) good.push_back(u);
    }

    if (good.empty()) {
        cout << "None\n";
    } else {
        sort(good.begin(), good.end(), greater<int>());
        for (size_t i = 0; i < good.size(); ++i) {
            if (i) cout << ' ';
            cout << good[i];
        }
        cout << "\n";
    }
    return 0;
}
