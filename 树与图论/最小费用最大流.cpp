#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=5005,INF=4e18;
struct Edge
{
    int v,w,c,id;
};
vector<Edge> G[N];
int n,m,s,t,dis[N],pre[N],idx[N];
bool vis[N];
void AddEdge(int u,int v,int w,int c)
{
    int a=G[u].size(),b=G[v].size();
    G[u].push_back({v,w,c,b+(u==v)});
    G[v].push_back({u,0,-c,a}); // 反向边用于撤销已选流量
}
bool Spfa()
{
    fill(dis,dis+n+1,INF);
    queue<int> q;
    dis[s]=0,q.push(s),vis[s]=1;
    while(q.size())
    {
        int u=q.front();q.pop();vis[u]=0;
        for(int i=0;i<G[u].size();i++)
        {
            Edge e=G[u][i];
            if(e.w&&dis[e.v]>dis[u]+e.c)
            {
                dis[e.v]=dis[u]+e.c,pre[e.v]=u,idx[e.v]=i;
                if(!vis[e.v]) q.push(e.v),vis[e.v]=1;
            }
        }
    }
    return dis[t]!=INF;
}
signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);cout.tie(0);
    cin>>n>>m>>s>>t;
    for(int i=1,u,v,w,c;i<=m;i++) cin>>u>>v>>w>>c,AddEdge(u,v,w,c);
    int flow=0,cost=0;
    while(Spfa())
    {
        int f=INF;
        for(int v=t;v!=s;v=pre[v]) f=min(f,G[pre[v]][idx[v]].w);
        for(int v=t;v!=s;v=pre[v])
        {
            Edge &e=G[pre[v]][idx[v]];
            e.w-=f,G[v][e.id].w+=f;
        }
        flow+=f,cost+=f*dis[t];
    }
    cout<<flow<<" "<<cost<<"\n";
    return 0;
}
