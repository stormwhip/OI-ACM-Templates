#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=1e6+5;
struct Node
{
    int32_t ch[26],link,len;
    int siz;
}t[N<<1];
int cnt[N],id[N<<1],tot=1,last=1,ans;
string s;
void Extend(int c)
{
    int u=++tot,p=last;
    t[u].len=t[p].len+1;t[u].siz=1;
    while(p&&!t[p].ch[c]) t[p].ch[c]=u,p=t[p].link;
    if(!p) t[u].link=1;
    else
    {
        int v=t[p].ch[c];
        if(t[p].len+1==t[v].len) t[u].link=v;
        else
        {
            int w=++tot;t[w]=t[v];
            t[w].len=t[p].len+1;t[w].siz=0; // 克隆状态不对应新的结束位置
            while(p&&t[p].ch[c]==v) t[p].ch[c]=w,p=t[p].link;
            t[u].link=t[v].link=w;
        }
    }
    last=u;
}
signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);cout.tie(0);
    cin>>s;
    for(char c:s) Extend(c-'a');
    for(int i=1;i<=tot;i++) cnt[t[i].len]++;
    for(int i=1;i<=s.size();i++) cnt[i]+=cnt[i-1];
    for(int i=1;i<=tot;i++) id[cnt[t[i].len]--]=i;
    for(int i=tot;i>1;i--) // 按长度递减，统计每个状态的结束位置个数
    {
        int u=id[i];
        if(t[u].siz>=2) ans=max(ans,t[u].siz*t[u].len);
        t[t[u].link].siz+=t[u].siz;
    }
    cout<<ans<<"\n";
    return 0;
}
