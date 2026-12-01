#include<bits/stdc++.h>
#define int long long
using namespace std;
typedef __int128 i128;
int n,r,m;
int Exgcd(int a,int b,int &x,int &y) // 求 ax+by=gcd(a,b)
{
	if(!b) return x=1,y=0,a;
	int d=Exgcd(b,a%b,y,x);
	y-=a/b*x;
	return d;
}
int Mod(i128 a,int p) // 用 128 位保存乘积，再化成非负余数
{
	return (a%p+p)%p;
}
signed main()
{
	ios::sync_with_stdio(false);
	cin.tie(0);cout.tie(0);
	cin>>n;
	m=1,r=0;
	for(int i=1;i<=n;i++)
	{
		int p,a,x,y;
		cin>>p>>a; // 要求 x≡a (mod p)，p 为正整数
		a=Mod(a,p);
		int d=Exgcd(m,p,x,y);
		if((a-r)%d)
		{
			cout<<-1<<"\n"; // 差不是最大公约数的倍数，无解
			return 0;
		}
		int q=p/d,k=Mod((i128)x*((a-r)/d),q);
		int lcm=(i128)m*q; // 各模数的最小公倍数必须在 long long 范围内
		r=Mod((i128)r+(i128)m*k,lcm),m=lcm;
	}
	cout<<r<<"\n"; // 全部解为 r+k*m，r 是最小非负解
	return 0;
}
