#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=10005;
struct Edge {int v,w;};
int n,m,siz[N],mx[N],root,total,limit,ask[105],ans[105];
bool vis[N];
vector<Edge> G[N];
void GetRoot(int u,int f)
{
    siz[u]=1,mx[u]=0;
    for(auto e:G[u]) if(e.v!=f&&!vis[e.v])
    {
        GetRoot(e.v,u),siz[u]+=siz[e.v];
        mx[u]=max(mx[u],siz[e.v]);
    }
    mx[u]=max(mx[u],total-siz[u]);
    if(!root||mx[u]<mx[root]) root=u;
}
void GetDist(int u,int f,int d,vector<int> &a)
{
    if(d>limit) return; // 边权非负，可剪去超出最大询问的距离
    a.push_back(d);
    for(auto e:G[u]) if(e.v!=f&&!vis[e.v]) GetDist(e.v,u,d+e.w,a);
}
int GetSize(int u,int f)
{
    int s=1;
    for(auto e:G[u]) if(e.v!=f&&!vis[e.v]) s+=GetSize(e.v,u);
    return s;
}
void Divide(int u)
{
    vis[u]=1;
    unordered_set<int> seen;
    seen.insert(0); // 重心本身也可作为路径端点
    for(auto e:G[u]) if(!vis[e.v])
    {
        vector<int> a;
        GetDist(e.v,u,e.w,a);
        for(int d:a) for(int i=1;i<=m;i++) if(!ans[i]&&ask[i]>=d&&seen.count(ask[i]-d)) ans[i]=1;
        for(int d:a) seen.insert(d); // 先查后插，避免把同一子树内的路径在此重复计算
    }
    for(auto e:G[u]) if(!vis[e.v])
    {
        total=GetSize(e.v,u),root=0; // 重新计算当前连通块大小，再寻找重心
        GetRoot(e.v,u);
        Divide(root);
    }
}
signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);cout.tie(0);
    cin>>n>>m;
    for(int i=1,u,v,w;i<n;i++) cin>>u>>v>>w,G[u].push_back({v,w}),G[v].push_back({u,w});
    for(int i=1;i<=m;i++) cin>>ask[i],limit=max(limit,ask[i]);
    total=n,root=0,GetRoot(1,0),Divide(root);
    for(int i=1;i<=m;i++) cout<<(ans[i]?"AYE":"NAY")<<"\n";
    return 0;
}
