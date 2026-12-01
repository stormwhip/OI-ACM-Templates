#include<bits/stdc++.h>
#define int long long
using namespace std;
const int INF=4e18;
int n;
signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);cout.tie(0);
    cin>>n;
    vector<vector<int> > w(n,vector<int>(n));
    for(int i=0;i<n;i++) for(int j=0;j<n;j++) cin>>w[i][j];
    int lim=1LL<<n;
    vector<vector<int> > f(lim,vector<int>(n,INF));
    f[1][0]=0; // 已访问集合为 {1}，当前位于 1
    for(int s=1;s<lim;s++)
        for(int u=0;u<n;u++)
        {
            if(f[s][u]==INF) continue;
            for(int v=0;v<n;v++)
            {
                if((s>>v&1)||w[u][v]<0) continue;
                int t=s|(1LL<<v); // 把 v 加入已访问集合
                f[t][v]=min(f[t][v],f[s][u]+w[u][v]);
            }
        }
    int ans=f[lim-1][n-1];
    cout<<(ans==INF?-1:ans)<<"\n";
    return 0;
}
