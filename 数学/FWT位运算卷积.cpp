#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=1<<18,Mod=998244353,Inv2=499122177;
int n,len,a[N],b[N],x[N],y[N];
void Fwt(int a[],int type,int op)
{
	for(int mid=1;mid<len;mid<<=1)
		for(int i=0;i<len;i+=mid<<1)
			for(int j=0;j<mid;j++)
			{
				int u=a[i+j],v=a[i+j+mid];
				if(type==0) a[i+j+mid]=(v+op*u+Mod)%Mod; // OR 变换
				if(type==1) a[i+j]=(u+op*v+Mod)%Mod; // AND 变换
				if(type==2) // XOR 的逆变换每层额外除以 2
				{
					a[i+j]=(u+v)%Mod,a[i+j+mid]=(u-v+Mod)%Mod;
					if(op==-1) a[i+j]=a[i+j]*Inv2%Mod,a[i+j+mid]=a[i+j+mid]*Inv2%Mod;
				}
			}
}
signed main()
{
	ios::sync_with_stdio(false);
	cin.tie(0);cout.tie(0);
	cin>>n;len=1<<n; // 向量长度为 2^n，要求 n<=18
	for(int i=0;i<len;i++) cin>>a[i],a[i]=(a[i]%Mod+Mod)%Mod;
	for(int i=0;i<len;i++) cin>>b[i],b[i]=(b[i]%Mod+Mod)%Mod;
	for(int type=0;type<3;type++)
	{
		copy(a,a+len,x),copy(b,b+len,y);
		Fwt(x,type,1),Fwt(y,type,1);
		for(int i=0;i<len;i++) x[i]=x[i]*y[i]%Mod;
		Fwt(x,type,-1);
		for(int i=0;i<len;i++) cout<<x[i]<<" \n"[i==len-1];
	}
	return 0;
}
