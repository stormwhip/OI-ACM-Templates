#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=505,INF=4e18;
int n,a[N][N],u[N],v[N],p[N],way[N],dis[N];
bool vis[N];
signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);cout.tie(0);
    cin>>n;
    for(int i=1;i<=n;i++) for(int j=1;j<=n;j++) cin>>a[i][j],a[i][j]=-a[i][j];
    for(int i=1;i<=n;i++)
    {
        p[0]=i;int j0=0;
        fill(dis,dis+n+1,INF);fill(vis,vis+n+1,0);
        do
        {
            vis[j0]=1;int x=p[j0],delta=INF,j1=0;
            for(int j=1;j<=n;j++) if(!vis[j])
            {
                int w=a[x][j]-u[x]-v[j];
                if(w<dis[j]) dis[j]=w,way[j]=j0;
                if(dis[j]<delta) delta=dis[j],j1=j;
            }
            for(int j=0;j<=n;j++)
                if(vis[j]) u[p[j]]+=delta,v[j]-=delta;
                else dis[j]-=delta;
            j0=j1;
        }while(p[j0]);
        do // 逆着增广路更换匹配
        {
            int j1=way[j0];p[j0]=p[j1];j0=j1;
        }while(j0);
    }
    int ans=0;vector<int> match(n+1);
    for(int j=1;j<=n;j++) ans-=a[p[j]][j],match[p[j]]=j;
    cout<<ans<<"\n";
    for(int i=1;i<=n;i++) cout<<match[i]<<" ";
    cout<<"\n";return 0;
}
