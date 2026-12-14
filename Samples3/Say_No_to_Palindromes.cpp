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
    ll n,q;
    cin>>n>>q;
    string s;
    cin>>s;
    vl pre1(n,0), pre2(n,0), pre3(n,0), pre4(n,0), pre5(n,0), pre6(n,0);
    char a='a',b='b',c='c',d='a',e='b',f='c';
    fori(0,n)
    {
        if(s[i]!=a)
            pre1[i] += abs(s[i]-a);
        if(s[i]!=b)
            pre2[i] += abs(s[i]-b);
        if(s[i]!=c)
            pre3[i] += abs(s[i]-c);
        if(s[i]!=d)
            pre4[i] += abs(s[i]-d);
        if(s[i]!=e)
            pre5[i] += abs(s[i]-e);
        if(s[i]!=f)
            pre6[i] += abs(s[i]-f);
        a++;
        b++;
        c++;
        d--;
        e--;
        f--;
        if(a=='d')
            a = 'a';
        if(b=='d')
            b = 'a';
        if(c=='d')
            c = 'a';
        if(d=='a'-1)
            d = 'c';
        if(e=='a'-1)
            e = 'c';
        if(f=='a'-1)
            f = 'c';
        
    }
    partial_sum(all(pre1),pre1.begin());
    partial_sum(all(pre2),pre2.begin());
    partial_sum(all(pre3),pre3.begin());
    pre1.insert(pre1.begin(),0LL);
    pre2.insert(pre2.begin(),0LL);
    pre3.insert(pre3.begin(),0LL);
    partial_sum(all(pre4),pre4.begin());
    partial_sum(all(pre5),pre5.begin());
    partial_sum(all(pre6),pre6.begin());
    pre4.insert(pre4.begin(),0LL);
    pre5.insert(pre5.begin(),0LL);
    pre6.insert(pre6.begin(),0LL);
    while(q--)
    {
        ll u,v;
        cin>>u>>v;
        cout<<min({pre1[v]-pre1[u-1],pre2[v]-pre2[u-1],pre3[v]-pre3[u-1],pre4[v]-pre4[u-1],pre5[v]-pre5[u-1],pre6[v]-pre6[u-1]});
        nl;
    }
    return 0;
}