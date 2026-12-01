#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=1e3+5;
const double E=1e-9;
int n;
double a[N][N],ans[N];
signed main()
{
	ios::sync_with_stdio(false);
	cin.tie(0);cout.tie(0);
	cin>>n;
	for(int i=1;i<=n;i++)
		for(int j=1;j<=n+1;j++) cin>>a[i][j];
	for(int i=1;i<=n;i++)
	{
		int p=i;
		for(int j=i+1;j<=n;j++) // 在尚未处理的行中选主元
			if(fabs(a[j][i])>fabs(a[p][i])) p=j;
		if(fabs(a[p][i])<E) // 主元接近 0 时按题意输出 No Solution
		{
			cout<<"No Solution";
			return 0;
		}
		for(int j=1;j<=n+1;j++) swap(a[p][j],a[i][j]);
		double t=a[i][i];
		for(int j=i;j<=n+1;j++) a[i][j]/=t; // 将主元归一化为 1
		for(int j=i+1;j<=n;j++)
		{
			t=a[j][i];
			for(int k=i;k<=n+1;k++) a[j][k]-=a[i][k]*t; // 消去主元下方同列的系数
		}
	}
	for(int i=n;i>=1;i--) // 从最后一行向上回代求解
	{
		ans[i]=a[i][n+1];
		for(int j=n;j>=i+1;j--) ans[i]-=ans[j]*a[i][j];
	}
	cout<<fixed<<setprecision(2);
	for(int i=1;i<=n;i++) cout<<ans[i]<<"\n";
	return 0;
}
