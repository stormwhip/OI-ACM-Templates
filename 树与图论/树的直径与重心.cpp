#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=2e5+5;
int n,dep[N],fa[N],siz[N],mx[N],ord[N];
vector<int> G[N];
int Bfs(int s)
{
    queue<int> q;
    for(int i=1;i<=n;i++) dep[i]=-1;
    q.push(s),dep[s]=0;
    int t=s;
    while(q.size())
    {
        int u=q.front();q.pop();
        if(dep[u]>dep[t]) t=u;
        for(int v:G[u]) if(dep[v]==-1) dep[v]=dep[u]+1,q.push(v);
    }
    return t;
}
signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);cout.tie(0);
    cin>>n;
    for(int i=1,u,v;i<n;i++) cin>>u>>v,G[u].push_back(v),G[v].push_back(u);
    int a=Bfs(1),b=Bfs(a);
    cout<<a<<" "<<b<<" "<<dep[b]<<"\n";
    int head=1,tail=1;ord[1]=1;
    while(head<=tail)
    {
        int u=ord[head++];
        for(int v:G[u]) if(v!=fa[u]) fa[v]=u,ord[++tail]=v;
    }
    int best=n;
    for(int i=n;i>=1;i--)
    {
        int u=ord[i];siz[u]++;
        mx[u]=max(mx[u],n-siz[u]); // 鐖朵翰鏂瑰悜鐨勮繛閫氬潡
        best=min(best,mx[u]);
        if(fa[u]) siz[fa[u]]+=siz[u],mx[fa[u]]=max(mx[fa[u]],siz[u]);
    }
    for(int i=1;i<=n;i++) if(mx[i]==best) cout<<i<<" ";
    cout<<"\n";
    return 0;
}
