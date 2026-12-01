#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=1e4+5;
int n,m,a[N],cnt,scc[N],pri[N],dp[N],ans;
vector <int> G[N],R[N],newG[N];
bool vis[N];
stack <int> stk;
set <pair<int,int> > s;
void Dfs1(int x) // 在原图 DFS，按访问完成顺序压栈
{
	vis[x]=1;
	for(int i=0;i<G[x].size();i++) if(!vis[G[x][i]]) Dfs1(G[x][i]);
	stk.push(x);
}
void Dfs2(int x,int now) // 在反图标记当前强连通分量，并累加点权
{
	scc[x]=now;
	pri[now]+=a[x];
	for(int i=0;i<R[x].size();i++) if(!scc[R[x][i]]) Dfs2(R[x][i],now);
}
void Kosaraju() // 按 Kosaraju 算法求强连通分量
{
	for(int i=1;i<=n;i++)
		for(int j=0;j<G[i].size();j++) R[G[i][j]].push_back(i);
	for(int i=1;i<=n;i++) if(!vis[i]) Dfs1(i);
	for(int i=1;i<=n;i++,stk.pop()) if(!scc[stk.top()]) Dfs2(stk.top(),++cnt); // 按完成时间递减遍历反图
}
signed main()
{
	ios::sync_with_stdio(false);
	cin.tie(0);cout.tie(0);
	cin>>n>>m;
	for(int i=1;i<=n;i++) cin>>a[i];
	for(int i=1;i<=m;i++)
	{
		int u,v;
		cin>>u>>v;
		G[u].push_back(v);
	}
	Kosaraju();
	for(int i=1;i<=n;i++)
		for(int j=0;j<G[i].size();j++)
			if(scc[i]!=scc[G[i][j]])
			{
				if(s.count({scc[i],scc[G[i][j]]})) continue; // 缩点后对分量间的有向边去重
				s.insert({scc[i],scc[G[i][j]]});
				newG[scc[i]].push_back(scc[G[i][j]]);
			}
	for(int i=1;i<=cnt;i++) dp[i]=pri[i]; // 每个分量都可以作为路径起点
	for(int i=1;i<=cnt;i++) // 分量编号已经是拓扑序，依次做最长路 DP
		for(int j=0;j<newG[i].size();j++) dp[newG[i][j]]=max(dp[newG[i][j]],dp[i]+pri[newG[i][j]]);
	for(int i=1;i<=cnt;i++) ans=max(ans,dp[i]);
	cout<<ans<<"\n";
	return 0;
}
