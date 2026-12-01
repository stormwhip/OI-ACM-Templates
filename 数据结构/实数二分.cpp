#include<bits/stdc++.h>
#define int long long
using namespace std;
double x;
bool Check(double mid)
{
    if(mid==0) return true;
    return mid<=x/mid; // mid^2<=x；改题时换成答案可行性判断
}
signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);cout.tie(0);
    cin>>x;
    double l=0,r=max(1.0,x); // l 可行，r 包含或超过答案
    for(int i=1;i<=100;i++)
    {
        double mid=(l+r)/2;
        if(Check(mid)) l=mid; // 可行，继续尝试更大的值
        else r=mid;
    }
    cout<<fixed<<setprecision(6)<<(l+r)/2<<"\n";
    return 0;
}
