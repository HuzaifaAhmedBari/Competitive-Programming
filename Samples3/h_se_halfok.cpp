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

int main()
{
    io;
    ll n;
    cin>>n;
    vll adj1(n+1);
    fori(0,n-1)
    {
        ll u,v;
        cin>>u>>v;
        adj1[u].push_back(v);
        adj1[v].push_back(u);
    }
    ll c = 1;
    ll cur = 0;
    function<void(ll,ll,ll)> d = [&](ll u,ll p, ll s) {
        if(s>cur)
        {
            cur = s;
            c = u;
        }
        for(ll v:adj1[u])
            if(v!=p)
                d(v,u,s+1);
    };
    d(1,-1,0);
    ll ans = 0;
    function<void(ll,ll,ll)> d1 = [&](ll u,ll p, ll s) {
        ans = max(ans,s);
        for(ll v:adj1[u])
            if(v!=p)
                d1(v,u,s+1);
    };
    d1(c,-1,0);
    cin>>n;
    vll adj(n+1);
    fori(0,n-1)
    {
        ll u,v;
        cin>>u>>v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    c = 1;
    cur = 0;
    function<void(ll,ll,ll)> d2 = [&](ll u,ll p, ll s) {
        if(s>cur)
        {
            cur = s;
            c = u;
        }
        for(ll v:adj[u])
            if(v!=p)
                d2(v,u,s+1);
    };
    d2(1,-1,0);
    cur = 0;
    vl dist1(n+1,LLONG_MAX);
    dist1[c] = 0;
    vl dist2(n+1,LLONG_MAX);
    ll z = 1;
    function<void(ll,ll,ll)> d3 = [&](ll u,ll p, ll s) {
        dist1[u] = s;
        if(s>cur)
        {
            cur = s;
            z = u;
        }
        for(ll v:adj[u])
            if(v!=p)
                d3(v,u,s+1);
    };
    d3(c,-1,0);
    function<void(ll,ll,ll)> d4 = [&](ll u,ll p, ll s) {
        dist2[u] = s;
        z = u;
        for(ll v:adj[u])
            if(v!=p)
                d4(v,u,s+1);
    };
    d4(z,-1,0);
    ll mx = LLONG_MAX;
    fori(1,n+1)
    {
        mx = min(mx,max(dist1[i],dist2[i]));
    }
    if(mx>=ans)
    {
        cout<<"FF";
    }
    else
    {
        cout<<"GGEZ";
    }
    nl;
    return 0;
}