#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=505,INF=4e18;
struct Edge {int v,w,id;};
struct Input {int u,v,w;};
vector<Edge> G[N];
vector<pair<int,int> > T[N];
vector<Input> E;
int n,m,q,dep[N],cur[N],fa[N],val[N];
bool side[N];
void AddEdge(int u,int v,int w)
{
    int a=G[u].size(),b=G[v].size();
    G[u].push_back({v,w,b+(u==v)}),G[v].push_back({u,w,a}); // 无向容量的反向初始容量也是 w
}
bool Bfs(int s,int t)
{
    fill(dep,dep+n+1,-1);
    queue<int> q;q.push(s);dep[s]=0;
    while(q.size())
    {
        int u=q.front();q.pop();
        for(auto e:G[u]) if(e.w&&dep[e.v]==-1) dep[e.v]=dep[u]+1,q.push(e.v);
    }
    return dep[t]!=-1;
}
int Dfs(int u,int t,int f)
{
    if(u==t) return f;
    for(int &i=cur[u];i<G[u].size();i++)
    {
        Edge &e=G[u][i];
        if(e.w&&dep[e.v]==dep[u]+1)
        {
            int x=Dfs(e.v,t,min(f,e.w));
            if(x) {e.w-=x;G[e.v][e.id].w+=x;return x;}
        }
    }
    return 0;
}
int MaxFlow(int s,int t)
{
    for(int i=1;i<=n;i++) G[i].clear();
    for(auto e:E) AddEdge(e.u,e.v,e.w);
    int ans=0,x;
    while(Bfs(s,t))
    {
        fill(cur,cur+n+1,0);
        while((x=Dfs(s,t,INF))) ans+=x;
    }
    for(int i=1;i<=n;i++) side[i]=(dep[i]!=-1); // 最后一次 BFS 标记残量网络源侧
    return ans;
}
int Query(int u,int f,int t,int w)
{
    if(u==t) return w;
    for(auto e:T[u]) if(e.first!=f)
    {
        int x=Query(e.first,u,t,min(w,e.second));
        if(x!=-1) return x;
    }
    return -1;
}
signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);cout.tie(0);
    cin>>n>>m>>q;
    for(int i=1,u,v,w;i<=m;i++) cin>>u>>v>>w,E.push_back({u,v,w});
    for(int i=2;i<=n;i++) fa[i]=1;
    for(int s=2;s<=n;s++)
    {
        int t=fa[s],f=MaxFlow(s,t);
        for(int i=s+1;i<=n;i++) if(fa[i]==t&&side[i]) fa[i]=s;
        if(t!=1&&side[fa[t]])
        {
            fa[s]=fa[t],fa[t]=s,val[s]=val[t],val[t]=f;
        }
        else val[s]=f;
    }
    for(int i=2;i<=n;i++) T[i].push_back({fa[i],val[i]}),T[fa[i]].push_back({i,val[i]});
    while(q--)
    {
        int u,v;cin>>u>>v;
        cout<<Query(u,0,v,INF)<<"\n";
    }
    return 0;
}
