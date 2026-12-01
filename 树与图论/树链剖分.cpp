#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=2e5+5;
int n,m,r,Mod,a[N],d[N],now;
int dep[N],top[N],son[N],siz[N],fa[N],dfn[N];
int sum[N<<2],lazy[N<<2];
vector <int> G[N];
void Dfs1(int r) // 求父节点、深度、子树大小及重儿子
{
	vector <int> q{r};
	dep[r]=1;
	for(int i=0;i<q.size();i++)
	{
		int u=q[i];
		for(auto v:G[u])
		{
			if(v==fa[u]) continue;
			fa[v]=u,dep[v]=dep[u]+1;
			q.push_back(v);
		}
	}
	for(int i=q.size()-1;i>=0;i--) // 逆序统计，保证先处理儿子
	{
		int u=q[i];
		siz[u]=1;
		for(auto v:G[u])
		{
			if(v==fa[u]) continue;
			siz[u]+=siz[v];
			if(siz[v]>siz[son[u]]) son[u]=v;
		}
	}
}
void Dfs2(int r) // 优先编号重链，记录链顶并按 DFS 序重排点权
{
	vector <int> s{r};
	while(s.size())
	{
		int t=s.back();s.pop_back();
		for(int u=t;u;u=son[u])
		{
			top[u]=t,dfn[u]=++now,d[now]=a[u];
			for(auto v:G[u])
				if(v!=fa[u]&&v!=son[u]) s.push_back(v); // 深处的轻儿子先出栈，保证子树区间连续
		}
	}
}
int Add(int x,int y) // 合并两个已归一化的余数，避免有符号加法溢出
{
	return x>=Mod-y?x-(Mod-y):x+y;
}
int Norm(int x) // 将权值归一化到 [0,Mod)
{
	x%=Mod;
	return x<0?x+Mod:x;
}
void PushUp(int p) // 用两个子区间的和更新父区间
{
	sum[p]=Add(sum[p<<1],sum[p<<1|1]);
}
void Apply(int p,int len,int k) // 给整段加 k，同时更新区间和与懒标记
{
	sum[p]=Add(sum[p],(__int128)k*len%Mod),lazy[p]=Add(lazy[p],k);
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
		sum[p]=d[l];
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
	if(x<=mid) ans=Add(ans,Query(p<<1,l,mid,x,y));
	if(y>mid) ans=Add(ans,Query(p<<1|1,mid+1,r,x,y));
	return ans;
}
signed main() // 读入树，处理路径和子树的加法及求和操作
{
	ios::sync_with_stdio(false);
	cin.tie(0);cout.tie(0);
	cin>>n>>m>>r>>Mod;
	for(int i=1;i<=n;i++) cin>>a[i],a[i]=Norm(a[i]);
	for(int i=1;i<n;i++)
	{
		int u,v;
		cin>>u>>v;
		G[u].push_back(v);
		G[v].push_back(u);
	}
	Dfs1(r);
	Dfs2(r);
	Build(1,1,n);
	while(m--)
	{
		int op,x,y,z;
		cin>>op>>x;
		if(op==1)
		{
			cin>>y>>z;z=Norm(z);
			while(top[x]!=top[y])
			{
				if(dep[top[x]]<dep[top[y]]) swap(x,y); // 优先处理链顶较深的一侧
				Update(1,1,n,dfn[top[x]],dfn[x],z);
				x=fa[top[x]]; // 处理完本段后跳到链顶的父节点
			}
			if(dep[x]>dep[y]) swap(x,y);
			Update(1,1,n,dfn[x],dfn[y],z); // 同链后直接更新剩余的一段
		}
		if(op==2)
		{
			cin>>y;int ans=0;
			while(top[x]!=top[y])
			{
				if(dep[top[x]]<dep[top[y]]) swap(x,y);
				ans=Add(ans,Query(1,1,n,dfn[top[x]],dfn[x]));
				x=fa[top[x]];
			}
			if(dep[x]>dep[y]) swap(x,y);
			ans=Add(ans,Query(1,1,n,dfn[x],dfn[y]));
			cout<<ans<<"\n";
		}
		if(op==3)
		{
			cin>>z;z=Norm(z);
			Update(1,1,n,dfn[x],dfn[x]+siz[x]-1,z); // 一棵子树在 DFS 序中对应连续区间
		}
		if(op==4) cout<<Query(1,1,n,dfn[x],dfn[x]+siz[x]-1)<<"\n";
	}
	return 0;
}
