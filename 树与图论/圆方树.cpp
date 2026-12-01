#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=400005;
vector<pair<int,int> > G[N];
vector<int> st;
vector<pair<int,int> > E;
int n,m,dfn[N],low[N],tim,cnt;
void Tarjan(int u,int pe)
{
    dfn[u]=low[u]=++tim;st.push_back(u);
    for(auto e:G[u])
    {
        int v=e.first,id=e.second;
        if(id==pe) continue; // 鍙烦杩囨潵杈癸紝淇濈暀閲嶈竟褰㈡垚鐨勮繑绁栬竟
        if(!dfn[v])
        {
            Tarjan(v,id);low[u]=min(low[u],low[v]);
            if(low[v]>=dfn[u])
            {
                ++cnt;E.push_back({u,cnt});
                while(1)
                {
                    int x=st.back();st.pop_back();E.push_back({x,cnt});
                    if(x==v) break;
                }
            }
        }
        else low[u]=min(low[u],dfn[v]);
    }
}
signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);cout.tie(0);
    cin>>n>>m;cnt=n;
    for(int i=1,u,v;i<=m;i++)
    {
        cin>>u>>v;
        if(u!=v) G[u].push_back({v,i}),G[v].push_back({u,i});
    }
    for(int i=1;i<=n;i++) if(!dfn[i]) Tarjan(i,0),st.pop_back();
    cout<<cnt<<" "<<E.size()<<"\n";
    for(auto e:E) cout<<e.first<<" "<<e.second<<"\n";
    return 0;
}
