#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=2e5+5;
int n,q,fa[N][20],dep[N],dfn[N],tim,sz[N];
bool key[N];
vector<int> G[N],tr[N];
void Dfs(int u,int f)
{
    dfn[u]=++tim,fa[u][0]=f,dep[u]=dep[f]+1;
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
bool Cmp(int u,int v) {return dfn[u]<dfn[v];}
int Solve(int u,int k)
{
    int ans=0;
    sz[u]=key[u];
    for(int v:tr[u])
    {
        ans+=Solve(v,k);
        ans+=sz[v]*(k-sz[v])*(dep[v]-dep[u]); // 经过此虚边的关键点对数乘原树距离
        sz[u]+=sz[v];
    }
    return ans;
}
signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);cout.tie(0);
    cin>>n>>q;
    for(int i=1,u,v;i<n;i++) cin>>u>>v,G[u].push_back(v),G[v].push_back(u);
    Dfs(1,0);
    while(q--)
    {
        int k;
        cin>>k;
        vector<int> a(k),st;
        for(int &u:a) cin>>u,key[u]=1;
        sort(a.begin(),a.end(),Cmp);
        int t=a.size();
        for(int i=1;i<t;i++) a.push_back(Lca(a[i-1],a[i])); // 相邻关键点的 LCA 足以补全虚树
        sort(a.begin(),a.end(),Cmp),a.erase(unique(a.begin(),a.end()),a.end());
        for(int u:a)
        {
            while(st.size()&&Lca(st.back(),u)!=st.back()) st.pop_back();
            if(st.size()) tr[st.back()].push_back(u);
            st.push_back(u);
        }
        cout<<Solve(a[0],k)<<"\n";
        for(int u:a) tr[u].clear(),key[u]=0,sz[u]=0; // 每组询问后清理使用过的节点
    }
    return 0;
}
