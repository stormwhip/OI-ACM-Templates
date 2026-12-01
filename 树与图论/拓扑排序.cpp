#include<bits/stdc++.h>
#define int long long
using namespace std;
void Solve()
{
    int n,m;
    cin>>n>>m;
    vector<vector<int>> g(n+1);
    vector<int> deg(n+1),ord;
    for(int i=0;i<m;i++)
    {
        int u,v;
        cin>>u>>v;
        g[u].push_back(v);
        deg[v]++;
    }
    queue<int> q;
    for(int i=1;i<=n;i++)
        if(deg[i]==0) q.push(i);
    while(!q.empty())
    {
        int u=q.front();
        q.pop();
        ord.push_back(u);
        for(int v:g[u])
            if(--deg[v]==0) q.push(v); // 入边全部处理后才可入队
    }
    if((int)ord.size()!=n) // 剩余顶点无法排入拓扑序
    {
        cout<<"-1\n";
        return;
    }
    for(int i=0;i<n;i++) cout<<ord[i]<<(i+1==n?'\n':' ');
}
signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);cout.tie(0);
    int T;
    cin>>T;
    while(T--) Solve();
    return 0;
}
