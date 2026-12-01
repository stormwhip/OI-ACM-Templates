#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=2e5+5;
int n,m,c[N];
int Lowbit(int x)
{
    return x&-x; // 取出二进制最低位的 1
}
void Add(int x,int k)
{
    for(;x<=n;x+=Lowbit(x)) c[x]+=k;
}
int Query(int x)
{
    int ans=0;
    for(;x;x-=Lowbit(x)) ans+=c[x];
    return ans;
}
void Solve()
{
    cin>>n>>m;
    fill(c+1,c+n+1,0);
    for(int i=1,x;i<=n;i++)
    {
        cin>>x;
        c[i]+=x;
        int j=i+Lowbit(i);
        if(j<=n) c[j]+=c[i]; // 将区间和传给父节点
    }
    while(m--)
    {
        int op,x,y;
        cin>>op>>x>>y;
        if(op==1) Add(x,y);
        else cout<<Query(y)-Query(x-1)<<"\n";
    }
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
