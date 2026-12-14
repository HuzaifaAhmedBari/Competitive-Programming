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
    ll t = 1;
    cin>>t;
    while(t--)
    {
        ll n;
        cin>>n;
        vs s(n);
        cin>>s;
        vector<set<ll>> adj(n+1);
        bool f = true;
        fori(0,n)
        {
            forj(0,n)
            {
                if(i==j and s[i][j]!='1')
                    f = false;
                if(i==j)
                    continue;
                if(s[i][j]=='1')
                    adj[i+1].insert(j+1);
            }
        }
        set<ll> st;
        set<ll> use;
        vb used(n,false);
        function<void(ll,ll)> dfs = [&](ll u,ll s) {
            use.insert(u);
            used[u] = true;
            for(auto x:adj[u])
            {
                if(use.count(x) or !adj[s].count(x))
                {
                    f = false;
                    return;
                }
                if(used[x])
                {
                    st.insert(x);
                    continue;
                }
                if(u!=s)
                    st.insert(x);
                dfs(x,s);
            } 
            use.erase(u);
        };
        fori(1,n+1)
        {
            dfs(i,i);
            for(auto x:st)
                adj[i].erase(x);
            st.clear();
            used.assign(n,false);
        }
        if(not f)
        {
            Yes(0);
            nl;
            continue;
        }
        ll cnt = 0;
        fori(1,n+1)
        {
            cnt += adj[i].size();
        }
        if(cnt!=n-1)
        {
            Yes(0);
            nl;
            continue;
        }
        vll res(n+1);
        fori(1,n+1)
        {
            for(auto x:adj[i])
                res[i].push_back(x),res[x].push_back(i);
        }
        vb visited(n+1,false);
        function<void(ll)> chk = [&](ll u) {
            visited[u] = true;
            for(ll v:res[u])
                if(not visited[v])
                    chk(v);
        };
        chk(1);
        fori(1,n+1)
        {
            f&=visited[i];
        }
        if(not f)
        {
            Yes(0);
            nl;
            continue;
        }
        Yes(1);
        nl;
        fori(1,n+1)
        {
            for(auto x:adj[i])
            {
                cout<<i<<" "<<x;
                nl;
            }
        }
    }
    return 0;
}