#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=2e5+5,L=-1000000,R=1000000,INF=4e18;
struct Line {int k,b;};
Line a[N];
int lc[N*22],rc[N*22],id[N*22],tot,cnt;
int Get(int p,int x) {return a[p].k*x+a[p].b;}
void Insert(int &p,int l,int r,int t)
{
    if(!p) p=++tot;
    if(!id[p]) {id[p]=t;return;}
    int mid=(l+r)>>1;
    if(Get(t,mid)>Get(id[p],mid)) swap(t,id[p]); // 当前节点保留中点取值更大的直线
    if(l==r) return;
    if(Get(t,l)>Get(id[p],l)) Insert(lc[p],l,mid,t);
    else if(Get(t,r)>Get(id[p],r)) Insert(rc[p],mid+1,r,t); // 两直线至多相交一次
}
int Query(int p,int l,int r,int x)
{
    if(!p) return -INF;
    int ans=id[p]?Get(id[p],x):-INF;
    if(l==r) return ans;
    int mid=(l+r)>>1;
    if(x<=mid) return max(ans,Query(lc[p],l,mid,x));
    return max(ans,Query(rc[p],mid+1,r,x));
}
signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);cout.tie(0);
    int q,root=0;
    cin>>q;
    while(q--)
    {
        int op,x,y;
        cin>>op>>x;
        if(op==1) cin>>y,a[++cnt]={x,y},Insert(root,L,R,cnt); // 插入 y=kx+b
        else
        {
            int ans=Query(root,L,R,x);
            if(ans==-INF) cout<<"EMPTY\n";
            else cout<<ans<<"\n";
        }
    }
    return 0;
}
