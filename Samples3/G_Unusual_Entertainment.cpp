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
        ll n,q;
        cin>>n>>q;
        vll adj(n+1);
        fori(0,n-1)
        {
            ll u,v;
            cin>>u>>v;
            adj[u].push_back(v);
            adj[v].push_back(u);
        }
        vl a(n);
        cin>>a;
        a.insert(a.begin(),0LL);
        map<ll,ll> idx;
        fori(1,n+1)
        {
            idx[a[i]] = i;
        }
        vector<tuple<ll,ll,ll,ll>> qu(q);
        fori(0,q)
        {
            ll u,v,w;
            cin>>u>>v>>w;
            qu[i] = {u,v,w,i};
        }
        vb visited(n+1,false);
        map<ll,ll> height, row;
        ll l = 0;
        function<void(ll,ll,ll)> pre = [&](ll u, ll p, ll h) {
            row[u] = l;
            height[u] = h;
            for(ll v:adj[u])
            {
                if(v==p)
                    continue;
                if(adj[u].size()>1)
                    l++;
                pre(v, u, h+1);
            }
        };
        pre(1, -1, 0);
        row[1] = l+1;
        sort(all(qu),[&](tuple<ll,ll,ll,ll> x, tuple<ll,ll,ll,ll> y) {
            auto [u1,v1,w1,i1] = x;
            auto [u2,v2,w2,i2] = y;
            if(row[w1]!=row[w2])
                return row[w1]<row[w2];
            return height[w1]>height[w2];
        });
        // for(auto x:qu)
        // {
        //     auto [a,b,c] = x;
        //     cout<<a<<" "<<b<<" "<<c<<" "<<row[c]<<" "<<height[c];
        //     nl;
        // }
        ordered_set<ll> os;
        ll cur = 0;
        vb ans(q,false);
        function<void(ll,ll)> dfs = [&](ll u, ll p) {
            visited[u] = true;
            for(ll v:adj[u])
            {
                if(visited[v])
                    continue;
                dfs(v, u);
                if(u==1)
                    os.clear();
            }
            os.insert(idx[u]);
            while(cur<q)
            {
                auto [a,b,c,i] = qu[cur];
                if(u!=c)
                    break;
                ll d = os.order_of_key(a);
                if(d!=os.size())
                {
                    ll z = *os.find_by_order(d);
                    // if(u==3 and a==1 and b==2)
                    // {
                    //     cout<<z;
                    //     nl;
                    // }
                    if(z>=a and z<=b)
                        ans[i] = true;
                }
                cur++;
            }
        };
        dfs(1, -1);
        fori(0,q)
        {
            auto [a,b,c,d] = qu[i];
            if(c==1)
                ans[d] = true;
        }
        fori(0,q)
        {
            auto [a,b,c,d] = qu[i];
            cout<<a<<" "<<b<<" "<<c<<" "<<d<<" "<<i<<" ";YES(ans[i]);
            // YES(ans[i]);
            nl;
        }
        nl;
    }
    return 0;
}