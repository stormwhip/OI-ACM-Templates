#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=(1<<23)+5,Mod=998244353,G=3;
int n,m,len=1,a[N],b[N],rev[N];
int Pow(int a,int b)
{
	int ans=1;
	while(b)
	{
		if(b&1) ans=ans*a%Mod;
		a=a*a%Mod,b>>=1;
	}
	return ans;
}
void Ntt(int a[],int op)
{
	for(int i=0;i<len;i++) if(i<rev[i]) swap(a[i],a[rev[i]]);
	for(int mid=1;mid<len;mid<<=1)
	{
		int wn=Pow(G,(Mod-1)/(mid<<1));
		if(op==-1) wn=Pow(wn,Mod-2); // 逆变换使用单位根的逆元
		for(int i=0;i<len;i+=mid<<1)
		{
			int w=1;
			for(int j=0;j<mid;j++,w=w*wn%Mod)
			{
				int x=a[i+j],y=w*a[i+j+mid]%Mod;
				a[i+j]=(x+y)%Mod,a[i+j+mid]=(x-y+Mod)%Mod;
			}
		}
	}
	if(op==-1)
	{
		int inv=Pow(len,Mod-2);
		for(int i=0;i<len;i++) a[i]=a[i]*inv%Mod;
	}
}
signed main()
{
	ios::sync_with_stdio(false);
	cin.tie(0);cout.tie(0);
	cin>>n>>m; // 两个多项式次数，随后按次数从低到高输入系数
	for(int i=0;i<=n;i++) cin>>a[i],a[i]=(a[i]%Mod+Mod)%Mod;
	for(int i=0;i<=m;i++) cin>>b[i],b[i]=(b[i]%Mod+Mod)%Mod;
	while(len<=n+m) len<<=1; // 本模数支持 len<=2^23
	for(int i=1;i<len;i++) rev[i]=(rev[i>>1]>>1)|((i&1)?len>>1:0);
	Ntt(a,1),Ntt(b,1);
	for(int i=0;i<len;i++) a[i]=a[i]*b[i]%Mod; // 点值相乘对应系数卷积
	Ntt(a,-1);
	for(int i=0;i<=n+m;i++) cout<<a[i]<<" \n"[i==n+m];
	return 0;
}
