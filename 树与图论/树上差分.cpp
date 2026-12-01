#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=2e5+5;
int n,m,fa[N][20],dep[N],d[N],ans;
vector<int> G[N];
void Dfs(int u,int f)
{
    fa[u][0]=f,dep[u]=dep[f]+1;
    for(int i=1;i<20;i++) fa[u][i]=fa[fa[u][i-1]][i-1];
    for(int v:G[u]) if(v!=f) Dfs(v,u);
}
int Lca(int u,int v)
{
    if(dep[u]<dep[v]) swap(u,v);
    for(int i=19;i>=0;i--) if(dep[fa[u][i]]>=dep[v]) u=fa[u][i];
    if(u==v) return u;
    for(int i=19;i>=0;i--) if(fa[u][i]!=fa[v][i]) u=fa[u][i],v=fa[v][i];
    return fa[u][0];
}
void Calc(int u,int f)
{
    for(int v:G[u]) if(v!=f) Calc(v,u),d[u]+=d[v]; // 子树差分和还原为点权
    ans=max(ans,d[u]);
}
signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);cout.tie(0);
    cin>>n>>m;
    for(int i=1,u,v;i<n;i++) cin>>u>>v,G[u].push_back(v),G[v].push_back(u);
    Dfs(1,0);
    for(int i=1,u,v;i<=m;i++)
    {
        cin>>u>>v;
        int w=Lca(u,v);
        d[u]++,d[v]++,d[w]--,d[fa[w][0]]--; // 点路径加一；边路径改为 d[w]-=2
    }
    Calc(1,0);
    cout<<ans<<"\n";
    return 0;
}
