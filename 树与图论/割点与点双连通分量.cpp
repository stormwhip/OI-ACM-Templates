#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=2e5+5;
int n,m,t,dfn[N],low[N];
bool cut[N];
vector<pair<int,int>> G[N];
vector<vector<int>> ans;
vector<int> s;
struct Node
{
    int u,id,i,son;
};
void Dfs(int rt)
{
    vector<Node> stk;
    dfn[rt]=low[rt]=++t;
    stk.push_back({rt,0,0,0});
    s.push_back(rt);
    while(!stk.empty())
    {
        Node &now=stk.back();
        int u=now.u;
        if(now.i<(int)G[u].size())
        {
            auto e=G[u][now.i++];
            int v=e.first,id=e.second;
            if(id==now.id) continue; // 只跳过进入当前点的那条边
            if(dfn[v]) low[u]=min(low[u],dfn[v]);
            else
            {
                now.son++;
                dfn[v]=low[v]=++t;
                s.push_back(v);
                stk.push_back({v,id,0,0});
            }
            continue;
        }
        if(u==rt)
        {
            cut[u]=(now.son>1); // 根有至少两个 DFS 子节点才是割点
            if(!now.son) ans.push_back({u});
            s.pop_back();
            break;
        }
        stk.pop_back();
        int p=stk.back().u;
        low[p]=min(low[p],low[u]);
        if(low[u]>=dfn[p]) // 子树无法绕过 p 到达其祖先，取出一个点双
        {
            if(p!=rt) cut[p]=true;
            ans.push_back({p}); // p 可能属于多个分量，留在点栈中
            while(s.back()!=u)
            {
                ans.back().push_back(s.back());
                s.pop_back();
            }
            ans.back().push_back(u);
            s.pop_back();
        }
    }
}
void Solve()
{
    cin>>n>>m;
    t=0;
    ans.clear();
    for(int i=1;i<=n;i++)
    {
        G[i].clear();
        dfn[i]=low[i]=0;
        cut[i]=false;
    }
    for(int i=1,u,v;i<=m;i++)
    {
        cin>>u>>v;
        if(u==v) continue;
        G[u].push_back({v,i});
        G[v].push_back({u,i});
    }
    for(int i=1;i<=n;i++) if(!dfn[i]) Dfs(i);
    cout<<count(cut+1,cut+n+1,true)<<"\n";
    for(int i=1;i<=n;i++) if(cut[i]) cout<<i<<" ";
    cout<<"\n"<<ans.size()<<"\n";
    for(const auto &v:ans)
    {
        cout<<v.size();
        for(int u:v) cout<<" "<<u;
        cout<<"\n";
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
