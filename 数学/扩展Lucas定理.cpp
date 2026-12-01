#include<bits/stdc++.h>
#define int long long
using namespace std;
typedef __int128 i128;
int n,k,mod;
int Pow(int a,int b,int p)
{
	int ans=1%p;
	while(b)
	{
		if(b&1) ans=(i128)ans*a%p;
		a=(i128)a*a%p,b>>=1;
	}
	return ans;
}
int Exgcd(int a,int b,int &x,int &y)
{
	if(!b) return x=1,y=0,a;
	int d=Exgcd(b,a%b,y,x);
	y-=a/b*x;
	return d;
}
int Inv(int a,int p) // a 与 p 互质时，用扩展欧几里得求逆元
{
	int x,y;
	Exgcd(a,p,x,y);
	return (x%p+p)%p;
}
int Count(int n,int p) // n! 中质因子 p 的指数
{
	int ans=0;
	while(n) n/=p,ans+=n;
	return ans;
}
int Fact(int n,int p,int q,vector<int> &f) // n! 去掉所有 p 因子后的乘积
{
	if(!n) return 1;
	return (i128)Pow(f[q],n/q,q)*f[n%q]%q*Fact(n/p,p,q,f)%q;
}
int Comb(int n,int k,int p,int q) // 计算 C(n,k) 对质数幂 q=p^e 取模
{
	vector<int> f(q+1,1);
	for(int i=1;i<=q;i++) f[i]=(i128)f[i-1]*(i%p?i:1)%q;
	int c=Count(n,p)-Count(k,p)-Count(n-k,p);
	int a=Fact(n,p,q,f),b=Fact(k,p,q,f),d=Fact(n-k,p,q,f);
	return (i128)a*Inv(b,q)%q*Inv(d,q)%q*Pow(p,c,q)%q;
}
signed main()
{
	ios::sync_with_stdio(false);
	cin.tie(0);cout.tie(0);
	cin>>n>>k>>mod; // 输出 C(n,k) mod mod，要求 mod<=2000000
	if(k<0||k>n||mod==1) return cout<<0<<"\n",0;
	int tmp=mod,ans=0;
	for(int p=2;p<=tmp/p;p++) if(tmp%p==0)
	{
		int q=1;
		while(tmp%p==0) tmp/=p,q*=p;
		int a=Comb(n,k,p,q),m=mod/q;
		ans=(ans+(i128)a*m%mod*Inv(m%q,q))%mod; // 两两互质的质数幂用 CRT 合并
	}
	if(tmp>1)
	{
		int q=tmp,a=Comb(n,k,tmp,q),m=mod/q;
		ans=(ans+(i128)a*m%mod*Inv(m%q,q))%mod;
	}
	cout<<ans<<"\n";
	return 0;
}
