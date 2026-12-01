#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=2e2+5,M=5e3+5,INF=1e15;
struct edge
{
	int v,w,id;
};
vector <edge> G[N];
int n,m,S,T,dep[N],cur[N];
bool Bfs() // 在残量网络分层，重置当前弧并判断汇点是否可达
{
	for(int i=1;i<=n;i++) dep[i]=-1,cur[i]=0;
	queue <int> q;
	q.push(S),dep[S]=0;
	while(q.size())
	{
		int u=q.front();
		q.pop();
		for(auto now:G[u])
		{
			int v=now.v,w=now.w;
			if(dep[v]==-1&&w)
			{
				dep[v]=dep[u]+1;
				q.push(v);
			}
		}
	}
	return dep[T]!=-1;
}
int Dfs(int u,int limit) // 沿分层图寻找一条增广路，返回实际增广量
{
	if(u==T) return limit;
	for(int i=cur[u];i<G[u].size();i++)
	{
		cur[u]=i; // 记录当前弧，下次从这里继续尝试
		int v=G[u][i].v,w=G[u][i].w;
		if(dep[v]==dep[u]+1&&w)
		{
			int t=Dfs(v,min(w,limit));
			if(t)
			{
				G[u][i].w-=t; // 减少正向残量，增加反向残量
				G[v][G[u][i].id].w+=t;
				return t;
			}
			else dep[v]=-1; // 从该点无法继续增广，本轮将其剪掉
		}
	}
	return 0;
}
int Dinic() // 反复分层并增广，累计最大流
{
	int r=0,flow;
	while(Bfs())
		while(flow=Dfs(S,INF))
			r+=flow;
	return r;
}
signed main() // 建立残量网络并输出源点到汇点的最大流
{
	ios::sync_with_stdio(false);
	cin.tie(0);cout.tie(0);
	cin>>n>>m>>S>>T;
	while(m--)
	{
		int u,v,w,idu,idv;
		cin>>u>>v>>w;
		idu=G[u].size(),idv=G[v].size();
		G[u].push_back({v,w,idv});
		G[v].push_back({u,0,idu}); // 反向边初始容量为 0，通过 id 与正向边配对
	}
	cout<<Dinic()<<"\n";
	return 0;
}
