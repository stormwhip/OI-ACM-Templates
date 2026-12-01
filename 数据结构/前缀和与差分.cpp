#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=2e5+5;
int n,m,q,a[N],d[N],s[N];
signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);cout.tie(0);
    cin>>n>>m>>q;
    for(int i=1;i<=n;i++) cin>>a[i],d[i]=a[i]-a[i-1];
    while(m--)
    {
        int l,r,v;
        cin>>l>>r>>v;
        d[l]+=v,d[r+1]-=v; // 在左端加入增量，在右端之后抵消
    }
    for(int i=1;i<=n;i++) a[i]=a[i-1]+d[i],s[i]=s[i-1]+a[i]; // 依次还原并构建前缀和
    while(q--)
    {
        int l,r;
        cin>>l>>r;
        cout<<s[r]-s[l-1]<<"\n"; // 区间和等于两个前缀和之差
    }
    return 0;
}
