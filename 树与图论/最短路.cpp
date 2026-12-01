#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=1e5+5,M=2e5+5;
struct edge
{
	int v,w;
};
int n,m,s,dis[N];
bool vis[N];
vector <edge> G[N];
priority_queue <pair<int,int> > q;
signed main()
{
	ios::sync_with_stdio(false);
	cin.tie(0);cout.tie(0);
	cin>>n>>m>>s; // 堆优化 Dijkstra，要求边权非负
	for(int i=1;i<=m;i++)
	{
		int u,v,w;
		cin>>u>>v>>w;
		G[u].push_back({v,w});
	}
	memset(dis,0x3f,sizeof(dis)); // 把未到达的点初始化为无穷大
	dis[s]=0,q.push(make_pair(0,s));
	while(q.size())
	{
		int u=q.top().second;q.pop();
		if(vis[u]) continue; // 首次出堆时最短路确定，跳过之后的重复记录
		vis[u]=1;
		for(auto now:G[u])
		{
			int v=now.v,w=now.w;
			if(dis[u]+w<dis[v]) // 尝试用途经 u 的路径松弛 v
			{
				dis[v]=dis[u]+w;
				q.push(make_pair(-dis[v],v)); // 大根堆存负距离，使当前距离最小的点先出堆
			}
		}
	}
	for(int i=1;i<=n;i++) cout<<dis[i]<<" ";
	cout<<"\n";
	return 0;
}
