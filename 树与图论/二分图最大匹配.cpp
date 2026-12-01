#include<bits/stdc++.h>
#define int long long
using namespace std;
vector<vector<int>> g;
vector<int> match,vis;
bool Dfs(int u,int t)
{
    for(int v:g[u])
    {
        if(vis[v]==t) continue;
        vis[v]=t; // 同一次增广中，每个右部点只访问一次
        if(match[v]==0||Dfs(match[v],t))
        {
            match[v]=u; // 右部点空闲，或原配对可沿增广路换开
            return true;
        }
    }
    return false;
}
void Solve()
{
    int n,m,e,ans=0;
    cin>>n>>m>>e;
    g.assign(n+1,{});
    match.assign(m+1,0);
    vis.assign(m+1,0);
    for(int i=0;i<e;i++)
    {
        int u,v;
        cin>>u>>v;
        g[u].push_back(v);
    }
    for(int i=1;i<=n;i++)
        if(Dfs(i,i)) ans++; // 用左部点编号作为本次搜索的时间戳
    cout<<ans<<"\n";
}
signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);cout.tie(0);
    int T;
    cin>>T;
    while(T--) Solve();
    return 0;
}
