#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=2e5+5;
int n,c[N],b[N],cnt[N],siz[N],son[N],dfn[N],ed[N],seq[N],tim,mx,val,ans[N];
vector<int> G[N];
void Dfs1(int u,int f)
{
    siz[u]=1,dfn[u]=++tim,seq[tim]=u;
    for(int v:G[u]) if(v!=f)
    {
        Dfs1(v,u),siz[u]+=siz[v];
        if(siz[v]>siz[son[u]]) son[u]=v;
    }
    ed[u]=tim;
}
void Add(int u)
{
    int x=c[u];
    cnt[x]++;
    if(cnt[x]>mx||(cnt[x]==mx&&b[x]<val)) mx=cnt[x],val=b[x];
}
void Dfs2(int u,int f,bool keep)
{
    for(int v:G[u]) if(v!=f&&v!=son[u]) Dfs2(v,u,0); // 杞诲効瀛愮畻瀹屽悗娓呯┖
    if(son[u]) Dfs2(son[u],u,1); // 淇濈暀閲嶅効瀛愮殑缁熻缁撴灉
    for(int v:G[u]) if(v!=f&&v!=son[u])
        for(int i=dfn[v];i<=ed[v];i++) Add(seq[i]);
    Add(u),ans[u]=val;
    if(!keep)
    {
        for(int i=dfn[u];i<=ed[u];i++) cnt[c[seq[i]]]--;
        mx=0,val=0; // 姝ゅ鍏ㄥ眬缁撴瀯鍘熸湰涓虹┖锛屾竻鎺夊瓙鏍戝悗鎭㈠涓虹┖
    }
}
signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);cout.tie(0);
    cin>>n;
    for(int i=1;i<=n;i++) cin>>c[i],b[i]=c[i];
    sort(b+1,b+n+1);
    int t=unique(b+1,b+n+1)-b-1;
    for(int i=1;i<=n;i++) c[i]=lower_bound(b+1,b+t+1,c[i])-b;
    for(int i=1,u,v;i<n;i++) cin>>u>>v,G[u].push_back(v),G[v].push_back(u);
    Dfs1(1,0),Dfs2(1,0,1);
    for(int i=1;i<=n;i++) cout<<ans[i]<<" \n"[i==n];
    return 0;
}
