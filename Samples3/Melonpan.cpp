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
    vll adj(n,vl(n));
    cin>>adj;
    queue<pii> q;
    q.push({0,0});
    vbb visited(n,vb(n,false));
    ll c = 2;
    function<bool(ll,ll)> safe = [&](ll x,ll y) {
        return x>=0 and x<n and y>=0 and y<n and not visited[x][y];
    };
    visited[0][0] = true;
    vll dist(n,vl(n,0));
    while(not q.empty())
    {
        ll x = q.size();
        fori(0,x)
        {
            auto u = q.front();
            q.pop();
            if(u==pii{n-1,n-1})
            {
                cout<<dist[n-1][n-1];
                nl;
                re;
            }
            for(auto dx:{-1,0,1,0})
            {
                for(auto dy:{-1,0,1,0})
                {
                    if(abs(dx)+abs(dy)!=1)
                        continue;
                    ll nx = u.fs+dx;
                    ll ny = u.sc+dy;
                    if(safe(nx,ny))
                    {
                        if(c&1)
                        {
                            if(adj[nx][ny]>adj[u.fs][u.sc])
                                ;
                            else
                                continue;
                        }
                        else
                        {
                            if(adj[nx][ny]<adj[u.fs][u.sc])
                                ;
                            else
                                continue;
                        }
                        visited[nx][ny] = true;
                        dist[nx][ny] = c;
                        q.push({nx,ny});
                    }
                }
            }
        }
        c++;
    }
    cout<<-1;
    nl;
    return 0;
}