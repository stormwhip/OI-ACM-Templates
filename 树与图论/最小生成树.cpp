#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=5e3+5,M=2e5+5;
struct edge
{
	int u,v,w;
	friend bool operator <(edge x,edge y) // 按边权升序比较，供 Kruskal 排序使用
	{
		return x.w<y.w;
	}
}G[M];
int n,m,f[N],ans,t;
int Find(int x) // 查找集合代表元并压缩路径
{
	if(f[x]==x) return x;
	return f[x]=Find(f[x]);
}
signed main()
{
	ios::sync_with_stdio(false);
	cin.tie(0);cout.tie(0);
	cin>>n>>m;
	for(int i=1;i<=m;i++) cin>>G[i].u>>G[i].v>>G[i].w;
	sort(G+1,G+m+1); // 按边权从小到大尝试加入
	for(int i=1;i<=n;i++) f[i]=i;
	for(int i=1;i<=m;i++)
	{
		int u=G[i].u,v=G[i].v,w=G[i].w;
		if(Find(u)!=Find(v)) // 仅连接不同集合，避免成环
		{
			f[Find(u)]=Find(v);
			ans+=w;
			t++;
		}
		if(t==n-1) break;
	}
	if(t==n-1) cout<<ans<<"\n"; // 选到 n-1 条边时得到生成树，否则图不连通
	else cout<<"orz\n";
	return 0;
}
