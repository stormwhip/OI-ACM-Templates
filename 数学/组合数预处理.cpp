#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=2e5+5,mod=1e9+7;
int fac[N],ifac[N];
int Pow(int a,int b)
{
    int ans=1;
    while(b)
    {
        if(b&1) ans=ans*a%mod;
        a=a*a%mod;
        b>>=1;
    }
    return ans;
}
void Init(int n)
{
    fac[0]=1;
    for(int i=1;i<=n;i++) fac[i]=fac[i-1]*i%mod;
    ifac[n]=Pow(fac[n],mod-2); // 用费马小定理求 n! 的逆元
    for(int i=n;i>=1;i--) ifac[i-1]=ifac[i]*i%mod; // 由 i! 的逆元倒推出 (i-1)! 的逆元
}
int C(int n,int m)
{
    if(m<0||m>n) return 0;
    return fac[n]*ifac[m]%mod*ifac[n-m]%mod;
}
void Solve()
{
    int n,q;
    cin>>n>>q;
    Init(n);
    while(q--)
    {
        int a,b;
        cin>>a>>b;
        cout<<C(a,b)<<"\n";
    }
}
signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);cout.tie(0);
    int T;
    cin>>T; // 读入测试组数
    while(T--) Solve();
    return 0;
}
