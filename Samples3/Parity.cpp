//Maqsad Nahi Bhoolna

#include<iostream>
#include<string>
#include<algorithm>
using namespace std;
#define ll long long int
#define ld long double
#define nl cout<<"\n"
#define re return 0

int main()
{
    string s;
    while(cin>>s)
    {
        if(s.front()=='#')
            break;
        ll c = 0;
        for(int i=0;i<s.size()-1;i++)
            c+=bool(s[i]=='1');
        if(s.back()=='e')
        {
            s.back() = '0';
            if(c&1)
                s.back() = '1';
        }
        else
        {
            s.back() = '1';
            if(c&1)
                s.back() = '0';
        }
        cout<<s;
        nl;
    }
    return 0;
}