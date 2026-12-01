#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=505,INF=4e18;
int n,m,g[N][N],d[N][N];
signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);cout.tie(0);
    cin>>n>>m;
    for(int i=1;i<=n;i++) for(int j=1;j<=n;j++) g[i][j]=d[i][j]=(i==j?0:INF);
    for(int i=1,u,v,w;i<=m;i++)
    {
        cin>>u>>v>>w;
        if(u!=v) g[u][v]=g[v][u]=d[u][v]=d[v][u]=min(g[u][v],w);
    }
    int ans=INF;
    for(int k=1;k<=n;k++)
    {
        for(int i=1;i<k;i++) for(int j=i+1;j<k;j++)
            if(d[i][j]<INF&&g[i][k]<INF&&g[k][j]<INF) ans=min(ans,d[i][j]+g[i][k]+g[k][j]);
        for(int i=1;i<=n;i++) for(int j=1;j<=n;j++)
            if(d[i][k]<INF&&d[k][j]<INF) d[i][j]=min(d[i][j],d[i][k]+d[k][j]);
    }
    if(ans==INF) cout<<"No solution.\n";
    else cout<<ans<<"\n";
    return 0;
}
