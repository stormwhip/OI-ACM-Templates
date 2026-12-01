#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=1e6+5;
int32_t ch[N][26],fail[N],cnt[N],vis[N];
int n,tot,ans;
string s;
vector<int32_t> q;
void Insert(string s)
{
    int u=0;
    for(char c:s)
    {
        int x=c-'a';
        if(!ch[u][x]) ch[u][x]=++tot;
        u=ch[u][x];
    }
    cnt[u]++; // 相同模式串分别计数
}
void Build()
{
    for(int i=0;i<26;i++) if(ch[0][i]) q.push_back(ch[0][i]);
    for(int i=0;i<q.size();i++)
    {
        int u=q[i];
        for(int j=0;j<26;j++)
        {
            int v=ch[u][j];
            if(v) fail[v]=ch[fail[u]][j],q.push_back(v);
            else ch[u][j]=ch[fail[u]][j]; // 补全转移，失配时自动跳转
        }
    }
}
signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);cout.tie(0);
    cin>>n;
    for(int i=1;i<=n;i++) cin>>s,Insert(s);
    Build();cin>>s;
    int u=0;
    for(char c:s) u=ch[u][c-'a'],vis[u]++;
    for(int i=q.size()-1;i>=0;i--) // 按 fail 树自底向上传播匹配次数
    {
        u=q[i];vis[fail[u]]+=vis[u];
    }
    for(int i=1;i<=tot;i++) if(vis[i]) ans+=cnt[i];
    cout<<ans<<"\n";
    return 0;
}
