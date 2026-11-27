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

class DSU {
public:
    ll n, components;
    vl parent, size;

    DSU(int n) : n(n), components(n) {
        parent.resize(n+1);
        size.resize(n+1, 1);
        iota(all(parent), 0);
    }

    ll find(ll x) {
        if (parent[x] != x)
            parent[x] = find(parent[x]);
        return parent[x];
    }

    bool unite(ll a, ll b) {
        a = find(a);
        b = find(b);
        if (a == b)
            return false;

        if (size[a] < size[b])
            swap(a, b);
        parent[b] = a;
        size[a] += size[b];
        components--;
        return true;
    }

    bool connected(ll a, ll b) {
        return find(a) == find(b);
    }

    ll getSize(ll x) {
        return size[find(x)];
    }
};

struct Edge {
    ll u, v, w;
    bool operator<(const Edge &e) const {
        return w < e.w;
    }
};

ll kruskal(ll n, vector<Edge> &edges) {
    sort(edges.begin(), edges.end());
    DSU dsu(n);
    ll total_weight = 0;

    for (auto &e : edges) {
        if (dsu.unite(e.u, e.v)) {
            total_weight += e.w;
            // store edge (e.u, e.v) if needed
        }
    }
    return total_weight;
}

int main()
{
    io;
    ll t = 1;
    cin>>t;
    while(t--)
    {
        ll c,n,m;
        cin>>c>>n>>m;
        vector<Edge> e;
        fori(0,m)
        {
            ll u,v,w;
            cin>>u>>v>>w;
            e.push_back(Edge{u,v,w});
        }  
        cout<<kruskal(n,e)*c;
        nl;
    }
    return 0;
}