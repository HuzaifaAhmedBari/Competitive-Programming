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
    vl prea(n,0), preb(n,0), prec(n,0);
    fori(0,n)
    {
        if(s[i]=='A')
            prea[i]++;
        else if(s[i]=='B')
            preb[i]++;
        else
            prec[i]++;
    }
    partial_sum(all(prea),prea.begin());
    partial_sum(all(preb),preb.begin());
    partial_sum(all(prec),prec.begin());
    bool f = false;
    function<ll(ll,ll)> fine = [&](ll x, ll l) {
        ll z1 = (prea[x]-prea[l]>=1) + (preb[x]-preb[l]>=1) + (prec[x]-prec[l]>=1);
        ll z2 = (prea[n-1]-prea[x]>=1) + (preb[n-1]-preb[x]>=1) + (prec[n-1]-prec[x]>=1);
        if(z1==3 and z2==3)
            return 1LL;
        if(z1<3 and z2<3)
            return 0LL;
        if(z1==3)
            return -1LL;
        return 2LL;
    };
    ll ans = 0;
    fori(0,n)
    {
        if(not f)
        {
            if(prea[i] and preb[i] and prec[i])
                f = true;
        }
        if(f)
        {
            ll l = i+1,r=n-1,idx=-1;
            while(l<=r)
            {
                ll mid = l+(r-l)/2;
                ll z = fine(mid,i);
                if(z==1)
                {
                    idx = mid;
                    break;
                }
                else if(z==0)
                    break;
                else if(z==-1)
                {
                    r = mid-1;
                }
                else
                {
                    l = mid+1;
                }
            }
            if(idx==-1)
                break;
            ll c1 = idx, c2 = idx;
            l = i+1,r = idx;
            while(l<=r)
            {
                ll mid = l+(r-l)/2;
                if(fine(mid,i)==1LL)
                {
                    c1 = mid;
                    r = mid-1;
                }
                else
                {
                    l = mid+1;
                }
            }
            ans += (idx+1)-c1;
            l = idx+1,r=n-1;
            while(l<=r)
            {
                ll mid = l+(r-l)/2;
                if(fine(mid,i)==1LL)
                {
                    c2 = mid;
                    l = mid+1;
                }
                else
                {
                    r = mid-1;
                }
            }
            ans += c2-idx;
        }
    }
    cout<<ans;
    nl;
    return 0;
}