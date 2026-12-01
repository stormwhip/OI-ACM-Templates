#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=5e5+5;
int n,m,t,dfn[N],low[N];
vector <pair<int,int> > G[N];
vector <vector<int> > ans;
stack <int> s;
void Dfs(int u,int lst) // 计算 dfn、low，并用点栈提取边双连通分量
{
	dfn[u]=low[u]=++t;
	s.push(u);
	for(auto now:G[u])
	{
		if(now.second==(lst^1)) continue; // 只跳过入边的反向边，保留指向父节点的重边
		int v=now.first;
		if(!dfn[v])
		{
			Dfs(v,now.second);
			low[u]=min(low[u],low[v]);
		}
		else low[u]=min(low[u],dfn[v]); // 已访问邻点用 dfn 更新 low
	}
	if(low[u]==dfn[u]) // 子树无法到达 u 的祖先，从栈顶弹出该分量
	{
		vector <int> v;
		v.push_back(u);
		while(s.top()!=u) v.push_back(s.top()),s.pop();
		s.pop();
		ans.push_back(v);
	}
}
signed main()
{
	ios::sync_with_stdio(false);
	cin.tie(0);cout.tie(0);
	cin>>n>>m;
	for(int i=1,u,v;i<=m;i++)
		cin>>u>>v,
		G[u].push_back(make_pair(v,i*2)),
		G[v].push_back(make_pair(u,i*2+1));
	for(int i=1;i<=n;i++) if(!dfn[i]) Dfs(i,0);
	cout<<ans.size()<<"\n";
	for(auto v:ans)
	{
		cout<<v.size()<<" ";
		for(auto u:v) cout<<u<<" ";
		cout<<"\n";
	}
	return 0;
}
