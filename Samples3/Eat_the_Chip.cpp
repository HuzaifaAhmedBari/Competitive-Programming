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
        ll h,w,x1,y1,x2,y2;
        cin>>h>>w>>y1>>x1>>y2>>x2;
        if(y1>=y2)
        {
            cout<<"Draw";
            nl;
            continue;
        }
        ll z = y2-y1;
        z--;
        if(!(z&1))
        {
            if(z==0)
            {
                if(abs(x2-x1)<=1)
                {
                    cout<<"Alice";
                    nl;
                    continue;
                }
                else
                {
                    cout<<"Draw";
                    nl;
                    continue;
                }
            }
            ll c = z/2;
            ll l1 = x1-c;
            l1--;
            ll r1 = x1+c;
            r1++;
            ll l2 = x2-c;
            ll r2 = x2+c;
            r2 = min(w,r2);
            r1 = min(w,r1);
            l1 = max(1LL,l1);
            l2 = max(1LL,l2);
            
            // cout<<l1<<" "<<r1<<" "<<l2<<" "<<r2;
            // nl;
            if(l1<=l2 and r1>=r2)
            {
                cout<<"Alice";
                nl;
                continue;
            }
            else
            {
                cout<<"Draw";
                nl;
                continue;
            }
        }
        else
        {
            ll c = z/2;
            ll d = z-z/2;
            ll l1 = x1-d;
            ll r1 = x1+d;
            ll l2 = x2-c;
            l2--;
            ll r2 = x2+c;
            r2++;
            r2 = min(w,r2);
            r1 = min(w,r1);
            l1 = max(1LL,l1);
            l2 = max(1LL,l2);
            // cout<<l1<<" "<<r1<<" "<<l2<<" "<<r2;
            // nl;
            if(l2<=l1 and r2>=r1)
            {
                cout<<"Bob";
                nl;
                continue;
            }
            else
            {
                cout<<"Draw";
                nl;
                continue;
            }
        }
    }
    return 0;
}