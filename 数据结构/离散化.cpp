#include<bits/stdc++.h>
#define int long long
using namespace std;
int Rank(const vector<int> &v,int x)
{
    return lower_bound(v.begin(),v.end(),x)-v.begin()+1;
}
void Solve()
{
    int n;
    cin>>n;
    vector<int> a(n);
    for(int &x:a) cin>>x;
    vector<int> v=a;
    sort(v.begin(),v.end());
    v.erase(unique(v.begin(),v.end()),v.end()); // 排序后去掉重复值
    for(int i=0;i<n;i++)
    {
        if(i) cout<<" ";
        cout<<Rank(v,a[i]);
    }
    cout<<"\n";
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
