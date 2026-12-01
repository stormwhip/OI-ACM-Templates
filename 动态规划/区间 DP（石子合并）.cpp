#include<bits/stdc++.h>
#define int long long
using namespace std;
void Solve()
{
    int n;
    cin>>n;
    vector<int> s(n+1);
    vector<vector<int>> f(n+1,vector<int>(n+1));
    for(int i=1;i<=n;i++)
    {
        int x;
        cin>>x;
        s[i]=s[i-1]+x;
    }
    for(int len=2;len<=n;len++)
        for(int l=1;l+len-1<=n;l++)
        {
            int r=l+len-1;
            f[l][r]=LLONG_MAX;
            for(int k=l;k<r;k++) // 最后合并 [l,k] 与 [k+1,r]
                f[l][r]=min(f[l][r],f[l][k]+f[k+1][r]+s[r]-s[l-1]);
        }
    cout<<f[1][n]<<"\n";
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
