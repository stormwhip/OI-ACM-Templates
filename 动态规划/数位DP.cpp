#include<bits/stdc++.h>
#define int long long
using namespace std;
int f[20][11][2];
vector<int> a;
int Dfs(int pos,int pre,int started,int limit)
{
    if(pos==(int)a.size()) return 1; // 鍖呭惈鏁板瓧 0锛屽仛鍖洪棿宸椂鑷姩鎶垫秷
    if(!limit&&f[pos][pre][started]!=-1) return f[pos][pre][started];
    int ans=0,up=limit?a[pos]:9;
    for(int x=0;x<=up;x++)
    {
        int now=started||(x!=0);
        if(started&&abs(x-pre)<2) continue; // 鏍规嵁棰樼洰鏇挎崲鐩搁偦鏁颁綅绾︽潫
        ans+=Dfs(pos+1,now?x:10,now,limit&&(x==up));
    }
    if(!limit) f[pos][pre][started]=ans;
    return ans;
}
int Calc(int x)
{
    if(x<0) return 0;
    a.clear();
    string s=to_string(x);
    for(char c:s) a.push_back(c-'0');
    memset(f,-1,sizeof(f));
    return Dfs(0,10,0,1);
}
signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);cout.tie(0);
    int l,r;
    cin>>l>>r;
    cout<<Calc(r)-Calc(l-1)<<"\n";
    return 0;
}
