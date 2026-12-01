#include<bits/stdc++.h>
#define int long long
using namespace std;
vector<pair<int,int>> Split(int n)
{
    vector<pair<int,int>> ans;
    for(int p=2;p<=n/p;p+=(p==2?1:2)) // 先试 2，再试奇数，用除法避免乘法溢出
    {
        if(n%p) continue;
        int cnt=0;
        while(n%p==0)
        {
            n/=p;
            cnt++;
        }
        ans.push_back({p,cnt});
    }
    if(n>1) ans.push_back({n,1}); // 剩下大于 1 的数必为质数
    return ans;
}
void Solve()
{
    int n;
    cin>>n;
    auto ans=Split(n);
    cout<<ans.size()<<"\n";
    for(auto p:ans) cout<<p.first<<" "<<p.second<<"\n";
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
