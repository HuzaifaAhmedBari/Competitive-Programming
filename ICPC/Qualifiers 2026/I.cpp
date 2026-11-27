//Maqsad Nahi Bhoolna
#pragma GCC optimize("Ofast")
#pragma GCC optimize("unroll-loops")

#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace std;
using namespace __gnu_pbds;

template <typename T>
using min_heap = priority_queue<T, vector<T>, greater<T>>;
template <typename T>
using max_heap = priority_queue<T>;
template <typename T>
using ordered_set = tree<T, null_type, less<T>, rb_tree_tag, tree_order_statistics_node_update>;
//find_by_order(k): returns iterator to k-th smallest element (0-based)
//order_of_key(x): returns number of elements strictly less than x

#define ll long long int
#define ld long double
#define nl cout<<"\n"
#define re return 0
#define fs first
#define sc second
#define MOD 1000000007
#define pii pair<ll,ll>

#define vl vector<ll>
#define vll vector<vector<ll>>
#define vpii vector<pair<ll,ll>>
#define vvpii vector<vector<pair<ll,ll>>>
#define vb vector<bool>
#define vbb vector<vector<bool>>
#define vc vector<char>
#define vcc vector<vector<char>>
#define vs vector<string>
#define vss vector<vector<string>>

#define all(vec) vec.begin(), vec.end()
#define allr(vec) vec.rbegin(), vec.rend()
#define sahi(vec) sort(vec.begin(),vec.end())
#define ulta(vec) sort(vec.rbegin(),vec.rend())

#define fori(a,b) for(ll i=a;i<b;i++)
#define forj(a,b) for(ll j=a;j<b;j++)
#define fork(a,b) for(ll k=a;k<b;k++)
#define forr(a,b) for(ll r=a;r>=b;r--)

#define yes(expr) (expr)? cout<<"yes" : cout<<"no"
#define Yes(expr) (expr)? cout<<"Yes" : cout<<"No"
#define YES(expr) (expr)? cout<<"YES" : cout<<"NO"
#define print(vec) for(auto x : vec) cout<<x<<" "

#define io ios_base::sync_with_stdio(false);cin.tie(nullptr)

template <typename A, typename B>
istream& operator>>(istream &in, pair<A,B> &p) {
    in >> p.first >> p.second;
    return in;
}

template <typename T>
istream& operator>>(istream &in, vector<T> &v) {
    for (auto &x : v) in >> x;
    return in;
}

template <typename A, typename B>
ostream& operator<<(ostream &out, const pair<A,B> &p) {
    out << p.first << " " << p.second;
    return out;
}

template <typename T>
ostream& operator<<(ostream &out, const vector<T> &v) {
    for (auto &x : v) out << x << " ";
    return out;
}

const ll INF = (LLONG_MAX);

struct Edge {
    ll u, v, w;
};

struct Node {
    ll val = (LLONG_MAX);

    Node() {}
    Node(ll v) : val(v) {}

    // Change The Merge Function According to Segments Overlap Required
    static Node merge(const Node &a, const Node &b) {
        return Node(min(a.val, b.val));
    }
};

class SegmentTree {
    ll n;
    vector<Node> tree;
    vl arr, lazy;
    vb has_lazy;

public:
    SegmentTree(const vl &input) {
        arr = input;
        n = arr.size();
        tree.assign(4 * n, Node());
        lazy.assign(4 * n, (LLONG_MAX));
        has_lazy.assign(4 * n, false);
        build(1, 0, n - 1);
    }

private:
    void build(ll idx, ll l, ll r) {
        if (l == r) {
            tree[idx] = Node(arr[l]);
            return;
        }
        ll mid = (l + r) / 2;
        build(2 * idx, l, mid);
        build(2 * idx + 1, mid + 1, r);
        tree[idx] = Node::merge(tree[2 * idx], tree[2 * idx + 1]);
    }

    void apply(ll idx, ll l, ll r, ll val) {
        // ----- Range Minimum Update -----
        tree[idx].val = min(tree[idx].val, val);
        lazy[idx] = min(lazy[idx], val);
        has_lazy[idx] = true;
    }

    void push(ll idx, ll l, ll r) {
        if (!has_lazy[idx] or l == r) return;
        ll mid = (l + r) / 2;
        apply(2 * idx, l, mid, lazy[idx]);
        apply(2 * idx + 1, mid + 1, r, lazy[idx]);
        lazy[idx] = (LLONG_MAX);
        has_lazy[idx] = false;
    }

    void update_range(ll ql, ll qr, ll val, ll idx, ll l, ll r) {
        push(idx, l, r);
        if (qr < l or r < ql) return;
        if (ql <= l and r <= qr) {
            apply(idx, l, r, val);
            return;
        }
        ll mid = (l + r) / 2;
        update_range(ql, qr, val, 2 * idx, l, mid);
        update_range(ql, qr, val, 2 * idx + 1, mid + 1, r);
        tree[idx] = Node::merge(tree[2 * idx], tree[2 * idx + 1]);
    }

    void update_point(ll pos, ll val, ll idx, ll l, ll r) {
        push(idx, l, r);
        if (l == r) {
            tree[idx] = Node(val);
            return;
        }
        ll mid = (l + r) / 2;
        if (pos <= mid)
            update_point(pos, val, 2 * idx, l, mid);
        else
            update_point(pos, val, 2 * idx + 1, mid + 1, r);
        tree[idx] = Node::merge(tree[2 * idx], tree[2 * idx + 1]);
    }

    Node query(ll ql, ll qr, ll idx, ll l, ll r) {
        push(idx, l, r);
        if (qr < l or r < ql)
            return Node();
        if (ql <= l and r <= qr)
            return tree[idx];
        ll mid = (l + r) / 2;
        return Node::merge(
            query(ql, qr, 2 * idx, l, mid),
            query(ql, qr, 2 * idx + 1, mid + 1, r)
        );
    }

public:
    // Public interfaces
    void update(ll l, ll r, ll val) { if (l <= r) update_range(l, r, val, 1, 0, n - 1); }     // range update
    void update(ll pos, ll val) { update_point(pos, val, 1, 0, n - 1); }          // point update
    ll query(ll l, ll r) { return query(l, r, 1, 0, n - 1).val; }
};
int main()
{
    io;
    ll t = 1;
    // cin>>t;
    while(t--)
    {
        ll n, m, s, t;
        cin >> n >> m >> s >> t;
        --s;
        --t;

        vector<Edge> edges(m);
        vvpii adj(n);

        fori(0,m)
        {
            ll u,v,w;
            cin>>u>>v>>w;
            --u;
            --v;

            edges[i] = {u,v,w};
            adj[u].push_back({v,i});
            adj[v].push_back({u,i});
        }

        auto dijkstra = [&](ll src, vl &dist, vl &par, vl &parEdge) {
            dist.assign(n, INF);
            par.assign(n, -1);
            parEdge.assign(n, -1);

            min_heap<pii> pq;
            dist[src] = 0;
            pq.push({0, src});

            while(!pq.empty()) {
                auto [d, u] = pq.top();
                pq.pop();

                if(d != dist[u]) continue;

                for(auto [v, id] : adj[u]) {
                    ll nd = d + edges[id].w;

                    if(nd < dist[v]) {
                        dist[v] = nd;
                        par[v] = u;
                        parEdge[v] = id;
                        pq.push({nd, v});
                    }
                }
            }
        };

        vl ds, dt, parS, parT, edgeS, edgeT;
        dijkstra(s,ds,parS,edgeS);
        dijkstra(t,dt,parT,edgeT);

        ll D = ds[t];
        vl path, pathEdges;

        for(ll v = t; v != s; v = parS[v])
        {
            path.push_back(v);
            pathEdges.push_back(edgeS[v]);
        }

        path.push_back(s);

        reverse(all(path));
        reverse(all(pathEdges));

        ll k = pathEdges.size();

        vl pos(n, -1);
        vb onPathEdge(m, false);

        fori(0,k+1)
            pos[path[i]] = i;

        for(auto id : pathEdges)
            onPathEdge[id] = true;

        fori(0,k)
            parT[path[i]] = path[i + 1];

        parT[t] = -1;

        vl order(n), orderT(n);

        iota(all(order), 0);
        iota(all(orderT), 0);

        sort(all(order), [&](ll a, ll b) {
            return ds[a] < ds[b];
        });

        sort(all(orderT), [&](ll a, ll b) {
            return dt[a] < dt[b];
        });

        vl L(n, -1), R(n, -1);

        for(auto v : order)
        {
            if(pos[v] != -1)
            {
                L[v] = pos[v];
            }
            else if(parS[v] != -1)
            {
                L[v] = L[parS[v]];
            }
        }

        for(auto v : orderT)
        {
            if(pos[v] != -1)
            {
                R[v] = pos[v];
            }
            else if(parT[v] != -1)
            {
                R[v] = R[parT[v]];
            }
        }

        vl initial(k, INF);
        SegmentTree seg(initial);

        fori(0,m)
        {
            if(onPathEdge[i])
                continue;

            auto [u,v,w] = edges[i];

            if(L[u]!=-1 and R[v] != -1 and L[u] < R[v])
            {
                ll cost = ds[u] + w + dt[v];
                seg.update(L[u], R[v] - 1, cost);
            }

            if(L[v] != -1 and R[u] != -1 and L[v] < R[u])
            {
                ll cost = ds[v] + w + dt[u];
                seg.update(L[v], R[u] - 1, cost);
            }
        }

        vl ans(m, D);
        fori(0,k)
        {
            ll best = seg.query(i, i);

            if(best == INF)
                ans[pathEdges[i]] = -1;
            else
                ans[pathEdges[i]] = best;
        }

        fori(0,ans.size())
        {
            cout<<ans[i];
            nl;
        }
    }
    return 0;
}