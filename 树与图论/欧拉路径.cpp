#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=200005;
vector<int> G[N],st,ans;
int n,m,in[N],out[N],pos[N];
signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);cout.tie(0);
    cin>>n>>m;
    for(int i=1,u,v;i<=m;i++) cin>>u>>v,G[u].push_back(v),out[u]++,in[v]++;
    int s=0,a=0,b=0;
    for(int i=1;i<=n;i++)
    {
        sort(G[i].begin(),G[i].end());
        if(out[i]&&!s) s=i;
        if(out[i]-in[i]==1) a++,s=i;
        else if(in[i]-out[i]==1) b++;
        else if(in[i]!=out[i]) {cout<<"No\n";return 0;}
    }
    if(!((a==1&&b==1)||(a==0&&b==0))) {cout<<"No\n";return 0;}
    if(!s) s=1;
    st.push_back(s);
    while(st.size())
    {
        int u=st.back();
        if(pos[u]<G[u].size()) st.push_back(G[u][pos[u]++]);
        else ans.push_back(u),st.pop_back(); // 无边可走时逆序加入答案
    }
    if(ans.size()!=m+1) {cout<<"No\n";return 0;}
    reverse(ans.begin(),ans.end());
    for(auto u:ans) cout<<u<<" ";
    cout<<"\n";return 0;
}
