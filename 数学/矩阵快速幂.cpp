#include<bits/stdc++.h>
#define int long long
using namespace std;
const int Mod=1e9+7;
using Matrix=vector<vector<int>>;
Matrix Mul(const Matrix &a,const Matrix &b)
{
    int n=a.size();
    Matrix c(n,vector<int>(n));
    for(int i=0;i<n;i++)
        for(int k=0;k<n;k++)
            for(int j=0;j<n;j++)
                c[i][j]=(c[i][j]+a[i][k]*b[k][j])%Mod;
    return c;
}
Matrix Pows(Matrix a,int k)
{
    int n=a.size();
    Matrix ans(n,vector<int>(n));
    for(int i=0;i<n;i++) ans[i][i]=1; // 用单位矩阵初始化
    for(;k;k>>=1)
    {
        if(k&1) ans=Mul(ans,a); // 当前二进制位为 1 时乘入底数
        a=Mul(a,a);
    }
    return ans;
}
void Solve()
{
    int n,k;
    cin>>n>>k;
    Matrix a(n,vector<int>(n));
    for(auto &row:a)
        for(int &x:row)
        {
            cin>>x;
            x%=Mod;
            if(x<0) x+=Mod;
        }
    Matrix ans=Pows(a,k);
    for(const auto &row:ans)
        for(int j=0;j<n;j++) cout<<row[j]<<(j+1==n?'\n':' ');
}
signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);cout.tie(0);
    int T;
    cin>>T;
    while(T--) Solve();
    return 0;
}
