#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=1e5+5,M=428;
int n,m,a[N];
int len,tot,L[M],R[M],dis[M],lazy[M],bel[N];
void Build() // 建立块边界、元素所属块及各块的原始和
{
	len=sqrt(n);
	tot=ceil(1.0*n/len);
	for(int i=1;i<=tot;i++) L[i]=(i-1)*len+1,R[i]=i*len;
	R[tot]=n;
	for(int i=1;i<=n;i++) bel[i]=(i-1)/len+1,dis[bel[i]]+=a[i];
}
void Update(int l,int r,int k) // 将闭区间 [l,r] 内的元素统一加 k
{
	int x=bel[l],y=bel[r];
	if(x==y)
	{
		for(int i=l;i<=r;i++) a[i]+=k,dis[x]+=k;
		return;
	}
	for(int i=l;i<=R[x];i++) a[i]+=k,dis[x]+=k;
	for(int i=x+1;i<y;i++) lazy[i]+=k; // 中间整块只修改懒标记，两端散块逐点修改
	for(int i=L[y];i<=r;i++) a[i]+=k,dis[y]+=k;
}
int Query(int l,int r) // 求闭区间 [l,r] 内元素和，计入块懒标记
{
	int x=bel[l],y=bel[r],ans=0;
	if(x==y)
	{
		for(int i=l;i<=r;i++) ans+=a[i]+lazy[x];
		return ans;
	}
	for(int i=l;i<=R[x];i++) ans+=a[i]+lazy[x];
	for(int i=x+1;i<y;i++) ans+=dis[i]+lazy[i]*len; // 整块取原始和加上懒标记乘块长
	for(int i=L[y];i<=r;i++) ans+=a[i]+lazy[y];
	return ans;
}
signed main() // 读入初始序列，处理区间加和区间求和
{
	ios::sync_with_stdio(false);
	cin.tie(0);cout.tie(0);
	cin>>n>>m;
	for(int i=1;i<=n;i++) cin>>a[i];
	Build();
	for(int i=1,op,x,y,k;i<=m;i++)
	{
		cin>>op>>x>>y;
		if(op==1) cin>>k,Update(x,y,k);
		else cout<<Query(x,y)<<"\n";
	}
	return 0;
}
