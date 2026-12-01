#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=2e5+5;
int n,m,a[N],b[N],rt[N],ls[N*25],rs[N*25],sum[N*25],tot,cnt;
int Insert(int p,int l,int r,int x)
{
    int q=++tot;
    ls[q]=ls[p],rs[q]=rs[p],sum[q]=sum[p]+1; // 复制旧版本，路径外的节点共享
    if(l==r) return q;
    int mid=(l+r)/2;
    if(x<=mid) ls[q]=Insert(ls[p],l,mid,x);
    else rs[q]=Insert(rs[p],mid+1,r,x);
    return q;
}
int Query(int p,int q,int l,int r,int k)
{
    if(l==r) return l;
    int mid=(l+r)/2,c=sum[ls[q]]-sum[ls[p]]; // 两个前缀相减得到区间左半部分的数量
    if(k<=c) return Query(ls[p],ls[q],l,mid,k);
    return Query(rs[p],rs[q],mid+1,r,k-c);
}
signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);cout.tie(0);
    cin>>n>>m;
    for(int i=1;i<=n;i++) cin>>a[i],b[i]=a[i];
    sort(b+1,b+n+1),cnt=unique(b+1,b+n+1)-b-1;
    for(int i=1;i<=n;i++) rt[i]=Insert(rt[i-1],1,cnt,lower_bound(b+1,b+cnt+1,a[i])-b);
    while(m--)
    {
        int l,r,k;
        cin>>l>>r>>k;
        cout<<b[Query(rt[l-1],rt[r],1,cnt,k)]<<"\n";
    }
    return 0;
}
