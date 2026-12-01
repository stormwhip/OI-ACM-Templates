#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=2e5+5,B=30;
int n,m,rt[N],ch[N*32][2],sum[N*32],tot;
int Insert(int p,int x)
{
    int root=++tot,q=root;
    ch[q][0]=ch[p][0],ch[q][1]=ch[p][1],sum[q]=sum[p]+1;
    for(int i=B;i>=0;i--)
    {
        int b=x>>i&1,old=ch[p][b],now=++tot;
        ch[now][0]=ch[old][0],ch[now][1]=ch[old][1],sum[now]=sum[old]+1;
        ch[q][b]=now,p=old,q=now; // 只复制插入路径上的节点
    }
    return root;
}
int Query(int p,int q,int x)
{
    int ans=0;
    for(int i=B;i>=0;i--)
    {
        int b=x>>i&1,t=b^1;
        if(sum[ch[q][t]]-sum[ch[p][t]]>0) ans|=1LL<<i,b=t; // 区间有相反位才可贪心选择
        p=ch[p][b],q=ch[q][b];
    }
    return ans;
}
signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);cout.tie(0);
    cin>>n>>m;
    for(int i=1,x;i<=n;i++) cin>>x,rt[i]=Insert(rt[i-1],x);
    while(m--)
    {
        int l,r,x;
        cin>>l>>r>>x;
        cout<<Query(rt[l-1],rt[r],x)<<"\n";
    }
    return 0;
}
