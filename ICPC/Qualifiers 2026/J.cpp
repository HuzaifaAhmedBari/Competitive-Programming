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

struct Chord {
    ll z, cnt, sum;
};

int main()
{
    io;
    ll t = 1;
    cin>>t;
    while(t--)
    {
        vl a(26);
        cin>>a;
        ll m;
        cin>>m;

        vector<Chord> chords(m);
        vll adj(26);

        fori(0,m)
        {
            char z,x,y;
            cin>>z>>x>>y;
            chords[i] = {z-'a',2,0};
            adj[x-'a'].push_back(i);
            adj[y-'a'].push_back(i);
        }

        string s;
        cin>>s;

        vl dist(26,LLONG_MAX);
        vb done(26,false);
        min_heap<pii> pq;

        fori(0,26)
        {
            if(a[i]!=-1)
            {
                dist[i] = a[i];
                pq.push({dist[i], i});
            }
        }

        while(!pq.empty())
        {
            auto [d,u] = pq.top();
            pq.pop();

            if(done[u] or d!=dist[u])
                continue;
            done[u] = true;

            for(auto id : adj[u])
            {
                chords[id].sum+=d;
                chords[id].cnt--;

                if(not chords[id].cnt)
                {
                    ll z = chords[id].z;
                    ll y = chords[id].sum;

                    if(y<dist[z])
                    {
                        dist[z] = y;
                        pq.push({y, z});
                    }
                }
            }
        }

        ll ans = 0;
        bool f = true;
        for(auto c:s)
        {
            if(dist[c-'a'] == LLONG_MAX)
            {
                f = false;
                break;
            }
            ans+=dist[c-'a'];
        }
        cout<<(f?ans:-1);
        nl;
    }
    return 0;
}