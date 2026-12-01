#include<bits/stdc++.h>
#define int long long
using namespace std;
typedef __int128 i128;
int Mul(int a,int b,int p) // 防止两个模数范围内的整数相乘溢出
{
	return (i128)a*b%p;
}
int Pow(int a,int b,int p)
{
	int ans=1%p;
	while(b)
	{
		if(b&1) ans=Mul(ans,a,p);
		a=Mul(a,a,p),b>>=1;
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
int Bsgs(int a,int b,int p) // 此时 gcd(a,p)=1，求 a^x=b (mod p)
{
	if(p==1) return 0;
	int t=sqrtl(p)+1,cur=b;
	unordered_map<int,int> mp;
	for(int j=0;j<t;j++) mp[cur]=j,cur=Mul(cur,a,p); // 保留最大 j 以求最小 x
	int step=Pow(a,t,p);cur=1%p;
	for(int i=1;i<=t+1;i++)
	{
		cur=Mul(cur,step,p);
		if(mp.count(cur)) return i*t-mp[cur];
	}
	return -1;
}
int Exbsgs(int a,int b,int p)
{
	a%=p,b%=p;
	if(p==1||b==1%p) return 0;
	int k=1,cnt=0,d;
	while((d=__gcd(a,p))>1) // 每次消去一个公因子，并记录幂次
	{
		if(b%d) return -1;
		p/=d,b/=d,k=Mul(k,a/d,p),cnt++;
		if(k==b) return cnt;
	}
	int x,y;
	Exgcd(k,p,x,y);
	x=(x%p+p)%p;
	int ans=Bsgs(a%p,Mul(b,x,p),p);
	return ans==-1?-1:ans+cnt;
}
signed main()
{
	ios::sync_with_stdio(false);
	cin.tie(0);cout.tie(0);
	int a,p,b;
	while(cin>>a>>p>>b&&(a||p||b))
	{
		int ans=Exbsgs(a,b,p); // 输入 a,p,b，解 a^x≡b (mod p)，p>0
		if(ans==-1) cout<<"No Solution\n";
		else cout<<ans<<"\n";
	}
	return 0;
}
