#include<bits/stdc++.h>
#define int long long
using namespace std;
int Pows(int a,int b,int p)
{
    int ans=1;
    while(b)
    {
        if(b&1) ans=(__int128)ans*a%p;
        a=(__int128)a*a%p;
        b>>=1;
    }
    return ans;
}
void Solve()
{
    int a,b,p;
    cin>>a>>b>>p;
    a%=p;b%=p;
    if(a<0) a+=p;
    if(b<0) b+=p;
    cout<<(int)((__int128)a*Pows(b,p-2,p)%p)<<"\n";
}
signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);cout.tie(0);
    int T;
    cin>>T;
    while(T--) Solve();
    return 0;
}
