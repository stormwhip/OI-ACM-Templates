#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=500005;
vector<int> G[N];
vector<pair<int,int> > Q[N];
int n,m,r,fa[N],anc[N],ans[N],par[N],pos[N];
bool vis[N];
int Find(int u)
{
    int r=u;
    while(fa[r]!=r) r=fa[r];
    while(fa[u]!=u) {int v=fa[u];fa[u]=r;u=v;}
    return r;
}
void Tarjan(int r)
{
    vector<int> st{r};fa[r]=r,anc[r]=r;
    while(st.size())
    {
        int u=st.back();
        if(pos[u]<G[u].size())
        {
            int v=G[u][pos[u]++];
            if(v==par[u]) continue;
            par[v]=u,fa[v]=v,anc[v]=v,st.push_back(v);
            continue;
        }
        vis[u]=1;
        for(auto e:Q[u]) if(vis[e.first]) ans[e.second]=anc[Find(e.first)];
        st.pop_back();
        if(par[u]) fa[Find(u)]=Find(par[u]),anc[Find(par[u])]=par[u];
    }
}
signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);cout.tie(0);
    cin>>n>>m>>r;
    for(int i=1,u,v;i<n;i++) cin>>u>>v,G[u].push_back(v),G[v].push_back(u);
    for(int i=1,u,v;i<=m;i++) cin>>u>>v,Q[u].push_back({v,i}),Q[v].push_back({u,i});
    Tarjan(r);
    for(int i=1;i<=m;i++) cout<<ans[i]<<"\n";
    return 0;
}
