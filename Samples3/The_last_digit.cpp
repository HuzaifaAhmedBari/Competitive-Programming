#include <bits/stdc++.h>
using namespace std;
#define ll long long int
#define nl cout<<"\n"
#define io ios_base::sync_with_stdio(false);cin.tie(nullptr)
ll modpow(ll a, ll b, ll m) {
    ll res = 1;
    while (b) {
        if (b & 1)
            res = (res * a) % m;
        a = (a * a) % m;
        b >>= 1;
    }
    return res;
}
int main()
{
    io;
    ll t = 1;
    cin>>t;
    while(t--)
    {
        ll a,b;
        cin>>a>>b;
        cout<<modpow(a,b,10);
        nl;
    }
    return 0;
}