#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=2e3+5;
struct node
{
	int to,cost;
};
vector <node> G[N];
int n,m,T,dis[N],cnt[N];
bool vis[N];
queue <int> q;
void SPFA() // 用 SPFA 判断从 1 号点可达的负环
{
	q.push(1);vis[1]=1;dis[1]=0;
	while(q.size())
	{
		int u=q.front();
		q.pop();vis[u]=0;
		for(int i=0;i<G[u].size();i++)
		{
			int v=G[u][i].to,w=G[u][i].cost;
			if(dis[u]+w<dis[v])
			{
				dis[v]=dis[u]+w;
				cnt[v]=cnt[u]+1; // 记录本次更新所得路径的边数
				if(cnt[v]>=n) // 路径达到 n 条边，判定存在可达负环
				{
					cout<<"YES\n";
					return;
				}
				if(!vis[v]) vis[v]=1,q.push(v);
			}
		}
	}
	cout<<"NO\n";
}
signed main()
{
	ios::sync_with_stdio(false);
	cin.tie(0);cout.tie(0);
	cin>>T;
	while(T--)
	{
		cin>>n>>m;
		while(q.size()) q.pop();
		for(int i=1;i<=n;i++) G[i].clear(),dis[i]=LLONG_MAX,cnt[i]=0,vis[i]=0;
		for(int i=1;i<=m;i++)
		{
			int u,v,w;
			cin>>u>>v>>w;
			if(w>=0) G[u].push_back({v,w}),G[v].push_back({u,w}); // 按题意，非负边双向，负边单向
			else G[u].push_back({v,w});
		}
		SPFA();
	}
	return 0;
}
