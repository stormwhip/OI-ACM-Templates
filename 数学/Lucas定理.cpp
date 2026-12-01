#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=1e6+5;
int T,n,m,mod,fac[N],ifac[N];
int Pow(int a,int b)
{
	int ans=1;
	while(b)
	{
		if(b&1) ans=ans*a%mod;
		a=a*a%mod,b>>=1;
	}
	return ans;
}
void Init() // mod 为素数，预处理 0 到 mod-1 的阶乘及逆元
{
	fac[0]=1;
	for(int i=1;i<mod;i++) fac[i]=fac[i-1]*i%mod;
	ifac[mod-1]=Pow(fac[mod-1],mod-2);
	for(int i=mod-1;i>=1;i--) ifac[i-1]=ifac[i]*i%mod;
}
int Lucas(int a,int b) // 按模数进制逐位拆分组合数
{
	if(!b) return 1;
	int x=a%mod,y=b%mod;
	if(y>x) return 0;
	return fac[x]*ifac[y]%mod*ifac[x-y]%mod*Lucas(a/mod,b/mod)%mod;
}
signed main()
{
	ios::sync_with_stdio(false);
	cin.tie(0);cout.tie(0);
	cin>>T;
	while(T--)
	{
		cin>>n>>m>>mod; // 输出 C(n+m,n)，要求 mod 为素数且 mod<N
		Init();
		cout<<Lucas(n+m,n)<<"\n";
	}
	return 0;
}
