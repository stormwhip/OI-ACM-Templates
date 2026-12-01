#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=3e5+5;
int n,m,ch[N][2],fa[N],rev[N],val[N],sum[N],stk[N];
bool IsRoot(int x) {return ch[fa[x]][0]!=x&&ch[fa[x]][1]!=x;}
void PushUp(int x) {sum[x]=sum[ch[x][0]]^sum[ch[x][1]]^val[x];}
void Reverse(int x) {if(x) swap(ch[x][0],ch[x][1]),rev[x]^=1;}
void PushDown(int x)
{
    if(rev[x]) Reverse(ch[x][0]),Reverse(ch[x][1]),rev[x]=0;
}
void Rotate(int x)
{
    int y=fa[x],z=fa[y],k=ch[y][1]==x,w=ch[x][k^1];
    if(!IsRoot(y)) ch[z][ch[z][1]==y]=x;
    fa[x]=z,ch[x][k^1]=y,fa[y]=x,ch[y][k]=w;
    if(w) fa[w]=y;
    PushUp(y),PushUp(x);
}
void Splay(int x)
{
    int t=0,y=x;
    stk[++t]=y;
    while(!IsRoot(y)) y=fa[y],stk[++t]=y;
    while(t) PushDown(stk[t--]); // 旋转前从上往下释放翻转标记
    while(!IsRoot(x))
    {
        y=fa[x];
        int z=fa[y];
        if(!IsRoot(y))
        {
            if((ch[y][1]==x)==(ch[z][1]==y)) Rotate(y);
            else Rotate(x);
        }
        Rotate(x);
    }
}
void Access(int x)
{
    for(int y=0;x;y=x,x=fa[x]) Splay(x),ch[x][1]=y,PushUp(x);
}
void MakeRoot(int x) {Access(x),Splay(x),Reverse(x);}
int FindRoot(int x)
{
    Access(x),Splay(x);
    while(PushDown(x),ch[x][0]) x=ch[x][0];
    Splay(x);
    return x;
}
void Split(int x,int y) {MakeRoot(x),Access(y),Splay(y);} // 路径 x 到 y 恰为 y 的辅助树
void Link(int x,int y)
{
    MakeRoot(x);
    if(FindRoot(y)!=x) fa[x]=y;
}
void Cut(int x,int y)
{
    Split(x,y);
    if(ch[y][0]==x&&!ch[x][1]) ch[y][0]=fa[x]=0,PushUp(y); // 仅切断直接相连的边
}
signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);cout.tie(0);
    cin>>n>>m;
    for(int i=1;i<=n;i++) cin>>val[i],sum[i]=val[i];
    while(m--)
    {
        int op,x,y;
        cin>>op>>x>>y;
        if(op==0) Split(x,y),cout<<sum[y]<<"\n"; // 查询前保证两点连通
        if(op==1) Link(x,y);
        if(op==2) Cut(x,y);
        if(op==3) Splay(x),val[x]=y,PushUp(x);
    }
    return 0;
}
