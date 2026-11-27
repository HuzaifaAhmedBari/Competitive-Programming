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

const int mod = 998244353;
template<int M> struct modint {
    int v;
    modint(long long x = 0) : v(x % M) { if (v < 0) v += M; }
    modint& operator+=(const modint& o) { if ((v += o.v) >= M) v -= M; return *this; }
    modint& operator-=(const modint& o) { if ((v -= o.v) < 0) v += M; return *this; }
    modint& operator*=(const modint& o) { v = 1LL * v * o.v % M; return *this; }
    modint& operator/=(const modint& o) { return *this *= o.inv(); }
    modint operator-() const { return modint() - *this; }
    modint pow(long long k) const {
        modint r = 1, x = *this;
        for (; k; k >>= 1) { if (k & 1) r *= x; x *= x; }
        return r;
    }
    modint inv() const { return pow(M - 2); }
    friend modint operator+(modint a, const modint& b) { return a += b; }
    friend modint operator-(modint a, const modint& b) { return a -= b; }
    friend modint operator*(modint a, const modint& b) { return a *= b; }
    friend modint operator/(modint a, const modint& b) { return a /= b; }
    friend bool operator==(const modint& a, const modint& b) { return a.v == b.v; }
    friend bool operator!=(const modint& a, const modint& b) { return a.v != b.v; }
    friend bool operator<(const modint& a, const modint& b) { return a.v < b.v; }
    friend istream& operator>>(istream& i, modint& m) { long long x; i >> x; m = x; return i; }
    friend ostream& operator<<(ostream& o, const modint& m) { return o << m.v; }
};
using mint = modint<mod>;

int main()
{
    io;
    ll n,m;
    cin>>n>>m;
    vvpii adj(n+1);
    fori(0,m)
    {
        ll u,v,w;
        cin>>u>>v>>w;
        adj[u].push_back(pii{v,w});
    }
    queue<ll> q;
    q.push(1);
    vl dig(n+1,LLONG_MAX), mn(n+1,LLONG_MAX), par(n+1,-1);
    vb visited(n+1,false);
    visited[1] = true;
    vector<mint> dist(n+1,INT_MAX);
    dig[1] = mn[1] = 0;
    dist[1] = 0;
    vl id(n+1,LLONG_MAX);
    id[1] = 0;
    while(not q.empty())
    {
        ll x = q.size();
        set<ll> s;
        vpii use;
        fori(0,x)
        {
            ll u = q.front();
            q.pop();
            for(auto [v,w]:adj[u])
            {
                if(visited[v])
                    continue;
                s.insert(v);
                if(dig[v]>id[u])
                {
                    dig[v] = id[u];
                    mn[v] = w;
                    par[v] = u;
                }
                else if(dig[v]==id[u])
                {
                    if(mn[v]>w)
                    {
                        mn[v] = w;
                        par[v] = u;
                    }
                }
            }
        }
        for(auto x:s)
        {
            dist[x] = (dist[par[x]]*10)+mn[x];
            use.push_back(pii{dig[x],mn[x]});
            q.push(x);
            visited[x] = true;
        }
        sahi(use);
        use.erase(unique(all(use)),use.end());
        for(auto x:s)
        {
            id[x] = lower_bound(all(use),pii{dig[x],mn[x]})-use.begin();
        }
    }
    fori(2,n+1)
    {
        cout<<dist[i];
        nl;
    }
    
    return 0;
}