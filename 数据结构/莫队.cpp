#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=2e5+5;
struct Node
{
    int l,r,id;
}q[N];
int n,m,k,a[N],cnt[N],ans[N],now,B;
vector<int> b;
bool Cmp(Node x,Node y)
{
    int a=(x.l-1)/B,b=(y.l-1)/B;
    if(a!=b) return a<b;
    return a&1?x.r>y.r:x.r<y.r; // 奇偶块交替排序，减少右端点移动
}
void Add(int x)
{
    now-=cnt[x]*cnt[x];cnt[x]++;now+=cnt[x]*cnt[x];
}
void Del(int x)
{
    now-=cnt[x]*cnt[x];cnt[x]--;now+=cnt[x]*cnt[x];
}
signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);cout.tie(0);
    cin>>n>>m>>k;
    for(int i=1;i<=n;i++) cin>>a[i],b.push_back(a[i]);
    sort(b.begin(),b.end());b.erase(unique(b.begin(),b.end()),b.end());
    for(int i=1;i<=n;i++) a[i]=lower_bound(b.begin(),b.end(),a[i])-b.begin();
    B=max(1LL,(int)sqrt(n));
    for(int i=1;i<=m;i++) cin>>q[i].l>>q[i].r,q[i].id=i;
    sort(q+1,q+m+1,Cmp);
    int l=1,r=0; // 当前维护的闭区间初始为空
    for(int i=1;i<=m;i++)
    {
        while(l>q[i].l) Add(a[--l]);
        while(r<q[i].r) Add(a[++r]);
        while(l<q[i].l) Del(a[l++]);
        while(r>q[i].r) Del(a[r--]);
        ans[q[i].id]=now;
    }
    for(int i=1;i<=m;i++) cout<<ans[i]<<"\n";
    return 0;
}
