#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=5e5+5,M=21;
int n,m,r,dep[N],fa[N][M];
vector<int> G[N];
void Build(int r)
{
    queue<int> q;
    q.push(r),dep[r]=1;
    while(q.size())
    {
        int u=q.front();q.pop();
        for(int v:G[u])
        {
            if(v==fa[u][0]) continue;
            fa[v][0]=u,dep[v]=dep[u]+1;
            for(int j=1;j<M;j++) fa[v][j]=fa[fa[v][j-1]][j-1]; // 两次跳 2^(j-1) 步
            q.push(v);
        }
    }
}
int Lca(int u,int v)
{
    if(dep[u]<dep[v]) swap(u,v);
    for(int j=M-1;j>=0;j--) if(dep[fa[u][j]]>=dep[v]) u=fa[u][j];
    if(u==v) return u;
    for(int j=M-1;j>=0;j--) if(fa[u][j]!=fa[v][j]) u=fa[u][j],v=fa[v][j]; // 保持在 LCA 下方
    return fa[u][0];
}
signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);cout.tie(0);
    cin>>n>>m>>r;
    for(int i=1,u,v;i<n;i++) cin>>u>>v,G[u].push_back(v),G[v].push_back(u);
    Build(r);
    while(m--)
    {
        int u,v;
        cin>>u>>v;
        cout<<Lca(u,v)<<"\n";
    }
    return 0;
}
