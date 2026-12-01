#include<bits/stdc++.h>
#define int long long
using namespace std;
void Solve()
{
    int n;
    cin>>n;
    vector<vector<int>> G(n+1);
    vector<int> a(n+1),fa(n+1),ord{1},f(n+1),g(n+1); // f 不选当前点，g 选当前点
    ord.reserve(n);
    for(int i=1;i<=n;i++) cin>>a[i];
    for(int i=1,u,v;i<n;i++)
    {
        cin>>u>>v;
        G[u].push_back(v);
        G[v].push_back(u);
    }
    for(int i=0;i<n;i++)
    {
        int u=ord[i];
        for(int v:G[u])
        {
            if(v==fa[u]) continue;
            fa[v]=u;
            ord.push_back(v);
        }
    }
    for(int i=n-1;i>=0;i--) // 先处理子节点，再合并到父节点
    {
        int u=ord[i];
        g[u]+=a[u];
        if(u==1) break;
        int p=fa[u];
        f[p]+=max(f[u],g[u]);
        g[p]+=f[u];
    }
    cout<<max(f[1],g[1])<<"\n";
}
signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);cout.tie(0);
    int T;
    cin>>T; // 读入测试组数
    while(T--) Solve();
    return 0;
}
