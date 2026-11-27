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

vl parent;
ll dijkstra(ll n, ll source, ll t, vvpii &adj, vvpii &ex)
{
    vll dist(2, vl(n+1, LLONG_MAX));
    dist[0][source] = 0;

    priority_queue<pair<pii,ll>, vector<pair<pii,ll>>, greater<>> pq;
    pq.push({{0, source},0});

    while (!pq.empty())
    {
        auto [x, c] = pq.top(); pq.pop();
        auto [d, u] = x;
        if(d > dist[c][u])
            continue;

        for (auto [v, w] : adj[u])
        {
            if(dist[c][u] + w < dist[c][v])
            {
                dist[c][v] = dist[c][u] + w;
                pq.push({{dist[c][v], v}, c});
            }
        }
        if(c==0)
        {
            for (auto [v, w] : ex[u])
            {
                if(dist[0][u] + w < dist[1][v])
                {
                    dist[1][v] = dist[0][u] + w;
                    pq.push({{dist[1][v], v}, 1});
                }
            }
        }

    }
    return min(dist[0][t],dist[1][t]);
}
vl getPath(ll target) {
    vl path;
    for (ll v = target; v != -1; v = parent[v])
        path.push_back(v);

    reverse(path.begin(), path.end());
    return path;
}

int main()
{
    io;
    ll te;
    cin>>te;
    while(te--)
    {
        ll n,m,k,s,t;
        cin>>n>>m>>k>>s>>t;
        vvpii adj(n+1);
        vvpii ex(n+1);
        fori(0,m)
        {
            ll u,v,w;
            cin>>u>>v>>w;
            adj[u].push_back(pii{v,w});
        }
        fori(0,k)
        {
            ll u,v,w;
            cin>>u>>v>>w;
            ex[u].push_back(pii{v,w});
            ex[v].push_back(pii{u,w});
        }
        ll z = dijkstra(n, s, t, adj, ex);
        cout<<((z==LLONG_MAX)?-1LL:z);
        nl;
    }

    return 0;
}