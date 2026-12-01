#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=2000005;
vector<int> G[N],st;
int n,m,dfn[N],low[N],id[N],pos[N],tim,cnt;
bool ins[N];
int Node(int x,int a)
{
    return 2*(x-1)+a; // 两个相邻编号分别表示变量为 0、1，异或 1 取反
}
void Tarjan(int u)
{
    vector<int> call;
    dfn[u]=low[u]=++tim;st.push_back(u);ins[u]=1;call.push_back(u);
    while(call.size())
    {
        int x=call.back();
        if(pos[x]<G[x].size())
        {
            int v=G[x][pos[x]++];
            if(!dfn[v]) dfn[v]=low[v]=++tim,st.push_back(v),ins[v]=1,call.push_back(v);
            else if(ins[v]) low[x]=min(low[x],dfn[v]);
            continue;
        }
        call.pop_back();
        if(call.size()) low[call.back()]=min(low[call.back()],low[x]);
        if(low[x]==dfn[x])
        {
            cnt++;
            while(1)
            {
                int v=st.back();st.pop_back();ins[v]=0;id[v]=cnt;
                if(v==x) break;
            }
        }
    }
}
signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);cout.tie(0);
    cin>>n>>m;
    for(int k=1,i,a,j,b;k<=m;k++)
    {
        cin>>i>>a>>j>>b;
        int x=Node(i,a),y=Node(j,b);
        G[x^1].push_back(y),G[y^1].push_back(x); // 不满足一侧，则必须满足另一侧
    }
    for(int i=0;i<2*n;i++) if(!dfn[i]) Tarjan(i);
    for(int i=1;i<=n;i++) if(id[Node(i,0)]==id[Node(i,1)])
    {
        cout<<"IMPOSSIBLE\n";return 0;
    }
    cout<<"POSSIBLE\n";
    for(int i=1;i<=n;i++) cout<<(id[Node(i,1)]<id[Node(i,0)])<<" ";
    cout<<"\n";return 0;
}
