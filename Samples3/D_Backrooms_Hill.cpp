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
        vl arr(n);
        cin>>arr;
        ordered_set<ll> o,e;
        fori(0,n)
        {
            if(i&1)
                o.insert(arr[i]);
            else
                e.insert(arr[i]);
        }
        if(n==1)
        {
            YES(1);
            nl;
            continue;
        }
        bool flag = false;
        if(*o.find_by_order(0)<*e.find_by_order(0))
        {
            if(n&1)
            {
                YES(0);
                nl;
                continue;
            }
            bool f = true;
            ll cur = LLONG_MIN;
            while(1)
            {
                if(f)
                {
                    if(o.empty())
                        break;
                    auto it = o.order_of_key(cur);
                    if(it==o.size())
                        break;
                    auto it2 = o.find_by_order(it);
                    cur = *it2;
                    o.erase(it2);
                }
                else
                {
                    if(e.empty())
                        break;
                    auto it = e.order_of_key(cur);
                    if(it==e.size())
                        break;
                    auto it2 = e.find_by_order(it);
                    cur = *it2;
                    e.erase(it2);
                }
                f = !f;
            }
            ordered_set<ll> o2,e2;
            fori(0,o.size())
            {
                o2.insert(-1LL**o.find_by_order(i));
            }
            fori(0,e.size())
            {
                e2.insert(-1LL**e.find_by_order(i));
            }
            cur = -cur;
            while(1)
            {
                if(f)
                {
                    if(o2.empty())
                        break;
                    auto it = o2.order_of_key(cur);
                    if(it==o2.size())
                        break;
                    auto it2 = o2.find_by_order(it);
                    cur = *it2;
                    o2.erase(it2);
                }
                else
                {
                    if(e2.empty())
                        break;
                    auto it = e2.order_of_key(cur);
                    if(it==e2.size())
                        break;
                    auto it2 = e2.find_by_order(it);
                    cur = *it2;
                    e2.erase(it2);
                }
                f = !f;
            }
            if(o2.empty() and e2.empty())
                flag = true;
        }
        else
        {
            bool f = false;
            ll cur = LLONG_MIN;
            while(1)
            {
                if(f)
                {
                    if(o.empty())
                        break;
                    auto it = o.order_of_key(cur);
                    if(it==o.size())
                        break;
                    auto it2 = o.find_by_order(it);
                    cur = *it2;
                    o.erase(it2);
                }
                else
                {
                    if(e.empty())
                        break;
                    auto it = e.order_of_key(cur);
                    if(it==e.size())
                        break;
                    auto it2 = e.find_by_order(it);
                    cur = *it2;
                    e.erase(it2);
                }
                f = !f;
            }
            ordered_set<ll> o2,e2;
            fori(0,o.size())
            {
                o2.insert(-1LL**o.find_by_order(i));
            }
            fori(0,e.size())
            {
                e2.insert(-1LL**e.find_by_order(i));
            }
            cur = -cur;
            while(1)
            {
                if(f)
                {
                    if(o2.empty())
                        break;
                    auto it = o2.order_of_key(cur);
                    if(it==o2.size())
                        break;
                    auto it2 = o2.find_by_order(it);
                    cur = *it2;
                    o2.erase(it2);
                }
                else
                {
                    if(e2.empty())
                        break;
                    auto it = e2.order_of_key(cur);
                    if(it==e2.size())
                        break;
                    auto it2 = e2.find_by_order(it);
                    cur = *it2;
                    e2.erase(it2);
                }
                f = !f;
            }
            if(o2.empty() and e2.empty())
                flag = true;
        }
        YES(flag);
        nl;
    }
    return 0;
}