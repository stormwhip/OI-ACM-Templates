#include<bits/stdc++.h>
#define int long long
using namespace std;
void Solve()
{
    string a,b;
    cin>>a>>b;
    if(a.size()<b.size()) swap(a,b);
    int m=b.size();
    vector<int> f(m+1);
    for(char x:a)
    {
        int pre=0;
        for(int j=1;j<=m;j++)
        {
            int t=f[j]; // 保存上一行同一列的值
            if(x==b[j-1]) f[j]=pre+1;
            else f[j]=max(f[j],f[j-1]);
            pre=t; // 下一列使用它作为左上角
        }
    }
    cout<<f[m]<<"\n";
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
