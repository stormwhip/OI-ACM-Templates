#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=1e6+5,Mod1=1000000007,Mod2=1000000009,Base=131;
int h1[N],h2[N],p1[N],p2[N];
int Get(int h[],int p[],int l,int r,int mod)
{
    return (h[r]-h[l-1]*p[r-l+1]%mod+mod)%mod; // 去掉前缀并对齐幂次
}
signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);cout.tie(0);
    string s;
    int q;
    cin>>s>>q;
    int n=s.size();s=" "+s;
    p1[0]=p2[0]=1;
    for(int i=1;i<=n;i++)
    {
        p1[i]=p1[i-1]*Base%Mod1,p2[i]=p2[i-1]*Base%Mod2;
        h1[i]=(h1[i-1]*Base+(unsigned char)s[i]+1)%Mod1;
        h2[i]=(h2[i-1]*Base+(unsigned char)s[i]+1)%Mod2;
    }
    while(q--)
    {
        int l,r,x,y;
        cin>>l>>r>>x>>y;
        bool ok=r-l==y-x&&Get(h1,p1,l,r,Mod1)==Get(h1,p1,x,y,Mod1)&&Get(h2,p2,l,r,Mod2)==Get(h2,p2,x,y,Mod2);
        cout<<(ok?"Yes":"No")<<"\n";
    }
    return 0;
}
