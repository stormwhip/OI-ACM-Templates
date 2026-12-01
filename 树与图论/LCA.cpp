#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=5e5+5,M=1e3+5;
int n,m,r,a[N],now;
int dep[N],dfn[N],siz[N],fa[N],son[N],top[N];
vector <int> G[N];
void Dfs1(int u) // 求深度、父节点、子树大小和重儿子
{
	dep[u]=dep[fa[u]]+1;
	siz[u]=1;
	for(auto v:G[u])
	{
		if(v==fa[u]) continue;
		fa[v]=u;
		Dfs1(v);
		siz[u]+=siz[v];
		if(siz[v]>siz[son[u]]) son[u]=v;
	}
}
void Dfs2(int u,int t) // 按重儿子优先遍历，求链顶和 DFS 序
{
	top[u]=t;
	dfn[u]=++now;
	if(!son[u]) return;
	Dfs2(son[u],t);
	for(auto v:G[u])
	{
		if(v==fa[u]||v==son[u]) continue;
		Dfs2(v,v);
	}
}
signed main() // 用树链剖分求两点最近公共祖先
{
	ios::sync_with_stdio(false);
	cin.tie(0);cout.tie(0);
	cin>>n>>m>>r;
	for(int i=1;i<n;i++)
	{
		int u,v;
		cin>>u>>v;
		G[u].push_back(v);
		G[v].push_back(u);
	}
	Dfs1(r);
	Dfs2(r,r);
	while(m--)
	{
		int x,y;
		cin>>x>>y;
		while(top[x]!=top[y]) // 两点不在同一条重链时，向上跳较深的链顶
		{
			if(dep[top[x]]<dep[top[y]]) swap(x,y);
			x=fa[top[x]];
		}
		if(dep[x]>dep[y]) swap(x,y); // 同链后，深度较小的点即最近公共祖先
		cout<<x<<"\n";
	}
	return 0;
}
