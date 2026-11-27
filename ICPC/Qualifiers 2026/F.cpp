#include <bits/stdc++.h>
using namespace std;
#define int long long

struct DSU {
    int n;
    vector<int> par, sz;

    DSU(int nodes) : n(nodes) {
        par.resize(n);
        iota(par.begin(), par.end(), 0);
        sz.assign(n, 1);
    }

    int get(int v) {
        if (par[v] == v) return v;
        return par[v] = get(par[v]);
    }

    void merge(int u, int v) {
        int pu = get(u), pv = get(v);
        if (pu == pv) return;
        if (sz[pu] < sz[pv]) swap(pu, pv);
        par[pv] = pu;
        sz[pu] += sz[pv];
    }

    int getSize(int v) {
        int p = get(v);
        return sz[p];
    }
};

struct Query {
    int target;
    int index;
};

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m, q;
    cin >> n >> m >> q;
    vector<vector<int>> g(n + 1);
    DSU dsu(n + 1);
    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
        dsu.merge(u, v);
    }
    string result(q, '0');
    vector<vector<Query>> rem(n + 1);
    for (int i = 0; i < q; i++) {
        int u, v;
        cin >> u >> v;
        if (dsu.get(u) != dsu.get(v)) {
            result[i] = '0';
        } else if (dsu.getSize(u) <= 6777) {
            result[i] = '1';
        } else {
            rem[u].push_back({v, i});
        }
    }
    vector<int> sources;
    for (int s = 1; s <= n; s++) {
        if (!rem[s].empty()) {
            sources.push_back(s);
        }
    }
    vector<uint64_t> vis(n + 1, 0);
    vector<uint64_t> front(n + 1, 0);
    vector<uint64_t> nextFront(n + 1, 0);
    vector<int> curr;
    vector<int> nxt;
    for (int i = 0; i < (int)sources.size(); i += 64) {
        int chunkSize = min(64LL, (int)sources.size() - i);
        curr.clear();
        for (int j = 0; j < chunkSize; j++) {
            int s = sources[i + j];
            uint64_t bit = (1ULL << j);
            vis[s] |= bit;
            front[s] |= bit;
            curr.push_back(s);
        }
        for (int d = 0; d < 6776 && !curr.empty(); d++) {
            nxt.clear();
            for (int v : curr) {
                uint64_t mask = front[v];
                front[v] = 0;
                for (int c : g[v]) {
                    uint64_t newBits = mask & ~vis[c];
                    if (newBits) {
                        vis[c] |= newBits;
                        if (nextFront[c] == 0) {
                            nxt.push_back(c);
                        }
                        nextFront[c] |= newBits;
                    }
                }
            }
            for (int v : nxt) {
                front[v] = nextFront[v];
                nextFront[v] = 0;
            }
            curr.swap(nxt);
        }
        for (int j = 0; j < chunkSize; j++) {
            int s = sources[i + j];
            for (auto& query : rem[s]) {
                if (vis[query.target] & (1ULL << j)) {
                    result[query.index] = '1';
                }
            }
        }
        fill(vis.begin(), vis.end(), 0);
        fill(front.begin(), front.end(), 0);
        fill(nextFront.begin(), nextFront.end(), 0);
    }
    cout << result << "\n";
}