#include<bits/stdc++.h>
#define int long long
using namespace std;
int ExGcd(int a,int b,int &x,int &y)
{
    if(!b)
    {
        x=1;y=0;
        return a;
    }
    int g=ExGcd(b,a%b,y,x); // 交换系数的位置，再代回 a、b
    y-=a/b*x;
    return g;
}
void Solve()
{
    int a,b,x,y;
    cin>>a>>b;
    int g=ExGcd(a,b,x,y);
    cout<<g<<" "<<x<<" "<<y<<"\n";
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
