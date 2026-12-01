#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=3e5+5;
struct Node
{
    int32_t ch[26],fail,len;
    int cnt;
}t[N];
int n,tot=1,last,ans;
string s;
int GetFail(int u,int p)
{
    while(p-t[u].len-1<0||s[p-t[u].len-1]!=s[p]) u=t[u].fail;
    return u;
}
signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);cout.tie(0);
    cin>>s;n=s.size();
    t[0].len=0;t[0].fail=1;t[1].len=-1;t[1].fail=1;
    for(int i=0;i<n;i++)
    {
        int c=s[i]-'a',p=GetFail(last,i);
        if(!t[p].ch[c])
        {
            int u=++tot;t[u].len=t[p].len+2;
            t[u].fail=t[GetFail(t[p].fail,i)].ch[c];
            t[p].ch[c]=u;
        }
        last=t[p].ch[c];t[last].cnt++;
    }
    for(int i=tot;i>=2;i--) // 节点创建顺序保证 fail 指向更早的节点
    {
        ans=max(ans,t[i].len*t[i].cnt);
        t[t[i].fail].cnt+=t[i].cnt;
    }
    cout<<ans<<"\n";
    return 0;
}
