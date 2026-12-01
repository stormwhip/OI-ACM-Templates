#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=1005;
int n,m,k,q,a[N][N],d[N][N],s[N][N];
void Add(int x1,int y1,int x2,int y2,int v)
{
    d[x1][y1]+=v,d[x2+1][y1]-=v;
    d[x1][y2+1]-=v,d[x2+1][y2+1]+=v; // 四角标记，前缀还原后只作用于矩形内部
}
signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);cout.tie(0);
    cin>>n>>m>>k>>q;
    for(int i=1;i<=n;i++) for(int j=1;j<=m;j++) cin>>a[i][j];
    while(k--)
    {
        int x1,y1,x2,y2,v;
        cin>>x1>>y1>>x2>>y2>>v;
        Add(x1,y1,x2,y2,v);
    }
    for(int i=1;i<=n;i++) for(int j=1;j<=m;j++)
    {
        d[i][j]+=d[i-1][j]+d[i][j-1]-d[i-1][j-1];
        a[i][j]+=d[i][j]; // 前缀还原出该位置所有操作的增量
        s[i][j]=a[i][j]+s[i-1][j]+s[i][j-1]-s[i-1][j-1];
    }
    while(q--)
    {
        int x1,y1,x2,y2;
        cin>>x1>>y1>>x2>>y2;
        cout<<s[x2][y2]-s[x1-1][y2]-s[x2][y1-1]+s[x1-1][y1-1]<<"\n"; // 容斥求矩形和
    }
    return 0;
}
