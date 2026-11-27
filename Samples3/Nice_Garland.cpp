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
    string s;
    cin>>s;
    map<char,ll> m0,m1,m2;
    fori(0,n)
    {
        if(i%3==0)
            m0[s[i]]++;
        else if(i%3==1)
            m1[s[i]]++;
        else
            m2[s[i]]++;
    }
    vector<char> st{'G','B','R'};
    ll mn = LLONG_MAX;
    if(n==1)
    {
        cout<<0;
        nl;
        cout<<s;
        nl;
        re;
    }
    char ans1,ans2,ans3;
    if(n==2)
    {
        if(s[0]!=s[1])
        {
            cout<<0;
            nl;
            cout<<s;
            nl;
        }
        else
        {
            cout<<1;
            nl;
            if(s[0]=='G')
            {
                cout<<'G'<<'B';
            }
            else
            {
                cout<<s[0]<<'G';
            }
            nl;
        }
        re;
    }
    for(char c1:st)
    {
        for(char c2:st)
        {
            if(c1==c2)
                continue;
            for(char c3:st)
            {
                if(c1==c3 or c2==c3)
                    continue;
                if(m0[c2]+m0[c3]+m1[c1]+m1[c3]+m2[c1]+m2[c2]<mn)
                {
                    mn = m0[c2]+m0[c3]+m1[c1]+m1[c3]+m2[c1]+m2[c2];
                    ans1=c1,ans2=c2,ans3=c3;
                }
            }
        }
    }
    cout<<mn;
    nl;
    fori(0,n)
    {
        if(i%3==0)
            cout<<ans1;
        else if(i%3==1)
            cout<<ans2;
        else
            cout<<ans3;
    }
    nl;
    return 0;
}