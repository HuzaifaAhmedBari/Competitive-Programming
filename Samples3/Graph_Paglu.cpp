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
    ll m,n;
    cin>>m>>n;
    ll a,b;
    cin>>a>>b;
    vs s(n);
    cin>>s;
    vll dp(n,vl(m,LLONG_MAX));
    dp[0][0] = 0;
    min_heap<pair<ll,pii>> pq;
    if(s[0][0]!='#')
        pq.push({0,{0,0}});
    vbb visited(n,vb(m,false));
    visited[0][0] = true;
    function<bool(ll,ll)> safe = [&](ll x,ll y) {
        return (x>=0 and y>=0 and x<n and y<m and s[x][y]!='#' and not visited[x][y]);
    };
    while(not pq.empty())
    {
        auto [c,d] = pq.top();
        pq.pop();
        auto [x,y] = d;
        if(x==n-1 and y==m-1)
        {
            cout<<c;
            nl;
            re;
        }
        ll z = a;
        if((x+y)%2==0)
            z = b;
        
        if(safe(x+1,y))
        {
            visited[x+1][y] = true;
            pq.push({c+z,{x+1,y}});
        }
        if(safe(x,y+1))
        {
            visited[x][y+1] = true;
            pq.push({c+z,{x,y+1}});
        }
        if(safe(x-1,y))
        {
            visited[x-1][y] = true;
            pq.push({c+z,{x-1,y}});
        }
        if(safe(x,y-1))
        {
            visited[x][y-1] = true;
            pq.push({c+z,{x,y-1}});
        }
    }
    cout<<"IMPOSSIBLE";
    nl;
    return 0;
}