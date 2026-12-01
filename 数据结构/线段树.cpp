#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=1e5+5;
int n,m,a[N],sum[N<<2],lazy[N<<2];
void PushUp(int p) // 用两个子区间的和更新父区间
{
	sum[p]=sum[p<<1]+sum[p<<1|1];
}
void Apply(int p,int len,int k) // 给整段加 k，同时更新区间和与懒标记
{
	sum[p]+=k*len,lazy[p]+=k;
}
void PushDown(int p,int l,int r) // 把当前节点的加法标记传给两个子区间
{
	if(!lazy[p]||l==r) return;
	int mid=(l+r)>>1;
	Apply(p<<1,mid-l+1,lazy[p]);
	Apply(p<<1|1,r-mid,lazy[p]);
	lazy[p]=0;
}
void Build(int p,int l,int r) // 以初始序列建立区间和线段树
{
	if(l==r)
	{
		sum[p]=a[l];
		return;
	}
	int mid=(l+r)>>1;
	Build(p<<1,l,mid);
	Build(p<<1|1,mid+1,r);
	PushUp(p);
}
void Update(int p,int l,int r,int x,int y,int k) // 给闭区间 [x,y] 内每个元素加 k
{
	if(x<=l&&r<=y)
	{
		Apply(p,r-l+1,k);
		return;
	}
	PushDown(p,l,r);
	int mid=(l+r)>>1;
	if(x<=mid) Update(p<<1,l,mid,x,y,k);
	if(y>mid) Update(p<<1|1,mid+1,r,x,y,k);
	PushUp(p);
}
int Query(int p,int l,int r,int x,int y) // 查询闭区间 [x,y] 的元素和
{
	if(x<=l&&r<=y) return sum[p];
	PushDown(p,l,r);
	int mid=(l+r)>>1,ans=0;
	if(x<=mid) ans+=Query(p<<1,l,mid,x,y);
	if(y>mid) ans+=Query(p<<1|1,mid+1,r,x,y);
	return ans;
}
signed main() // 读入初始序列，处理区间加和区间求和
{
	ios::sync_with_stdio(false);
	cin.tie(0);cout.tie(0);
	cin>>n>>m;
	for(int i=1;i<=n;i++) cin>>a[i];
	Build(1,1,n);
	for(int i=1,op,x,y,k;i<=m;i++)
	{
		cin>>op>>x>>y;
		if(op==1) cin>>k,Update(1,1,n,x,y,k);
		else cout<<Query(1,1,n,x,y)<<"\n";
	}
	return 0;
}
