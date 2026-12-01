#include<bits/stdc++.h>
#define int long long
using namespace std;
void Solve()
{
    int n;
    cin>>n;
    vector<int> a;
    a.reserve(n);
    for(int i=1,x;i<=n;i++)
    {
        cin>>x;
        auto it=lower_bound(a.begin(),a.end(),x); // 找到第一个不小于 x 的末尾值
        if(it==a.end()) a.push_back(x);
        else *it=x; // 保留该长度下更小的末尾值
    }
    cout<<a.size()<<"\n";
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
