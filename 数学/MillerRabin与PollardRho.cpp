#include<bits/stdc++.h>
#define int long long
using namespace std;
typedef unsigned long long ull;
typedef unsigned __int128 u128;
mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());
ull Mul(ull a,ull b,ull p)
{
	return (u128)a*b%p;
}
ull Pow(ull a,ull b,ull p)
{
	ull ans=1;
	while(b)
	{
		if(b&1) ans=Mul(ans,a,p);
		a=Mul(a,a,p),b>>=1;
	}
	return ans;
}
bool Prime(ull n) // 以下测试底数对全部 64 位无符号整数确定正确
{
	if(n<2) return false;
	for(ull p:{2ULL,3ULL,5ULL,7ULL,11ULL,13ULL,17ULL,19ULL,23ULL,29ULL,31ULL,37ULL})
		if(n%p==0) return n==p;
	ull d=n-1,s=0;
	while(!(d&1)) d>>=1,s++;
	for(ull a:{2ULL,325ULL,9375ULL,28178ULL,450775ULL,9780504ULL,1795265022ULL})
	{
		if(a%n==0) continue;
		ull x=Pow(a%n,d,n);
		if(x==1||x==n-1) continue;
		bool ok=false;
		for(ull i=1;i<s;i++)
		{
			x=Mul(x,x,n);
			if(x==n-1) {ok=true;break;}
		}
		if(!ok) return false;
	}
	return true;
}
ull Rho(ull n) // 随机构造序列，通过最大公约数寻找非平凡因子
{
	if(n%2==0) return 2;
	while(true)
	{
		ull c=rng()%(n-1)+1,y=rng()%(n-2)+2,x=0,ys=0,d=1,r=1;
		auto F=[&](ull v){return (ull)(((u128)Mul(v,v,n)+c)%n);};
		while(d==1)
		{
			x=y;
			for(ull i=0;i<r;i++) y=F(y);
			for(ull k=0;k<r&&d==1;k+=128)
			{
				ys=y;
				ull q=1,lim=min(128ULL,r-k);
				for(ull i=0;i<lim;i++)
				{
					y=F(y);
					q=Mul(q,x>y?x-y:y-x,n);
				}
				d=__gcd(q,n); // 把多次求最大公约数合并为一次
			}
			r<<=1;
		}
		if(d==n) do // 一批乘积为 0 时逐项回退查找因子
		{
			ys=F(ys),d=__gcd(x>ys?x-ys:ys-x,n);
		}while(d==1);
		if(d!=n) return d; // 找到 n 时更换随机参数重试
	}
}
void Factor(ull n,vector<ull> &v)
{
	if(n==1) return;
	if(Prime(n)) return v.push_back(n);
	ull d=Rho(n);
	Factor(d,v),Factor(n/d,v);
}
signed main()
{
	ios::sync_with_stdio(false);
	cin.tie(0);cout.tie(0);
	int T;
	cin>>T;
	while(T--)
	{
		ull n;
		cin>>n; // n>=2；若需完整分解，排序后统计 v 中相同元素
		if(Prime(n)) cout<<"Prime\n";
		else
		{
			vector<ull> v;
			Factor(n,v);
			cout<<*max_element(v.begin(),v.end())<<"\n";
		}
	}
	return 0;
}
