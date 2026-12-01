#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=505,Mod=1000000007;
int n,m,a[N][N];
int Pow(int a,int b)
{
	int ans=1;
	while(b)
	{
		if(b&1) ans=ans*a%Mod;
		a=a*a%Mod,b>>=1;
	}
	return ans;
}
int Det(int n) // 素数模数下高斯消元，计算矩阵行列式
{
	int ans=1;
	for(int i=1;i<=n;i++)
	{
		int p=i;
		while(p<=n&&!a[p][i]) p++;
		if(p>n) return 0;
		if(p!=i)
		{
			for(int j=i;j<=n;j++) swap(a[i][j],a[p][j]);
			ans=(Mod-ans)%Mod; // 交换两行，行列式变号
		}
		ans=ans*a[i][i]%Mod;
		int inv=Pow(a[i][i],Mod-2);
		for(int j=i+1;j<=n;j++)
		{
			int k=a[j][i]*inv%Mod;
			for(int l=i;l<=n;l++) a[j][l]=(a[j][l]-k*a[i][l]%Mod+Mod)%Mod;
		}
	}
	return ans;
}
signed main()
{
	ios::sync_with_stdio(false);
	cin.tie(0);cout.tie(0);
	cin>>n>>m;
	for(int i=1,u,v;i<=m;i++)
	{
		cin>>u>>v; // 无向边；重边按多条边计数，自环贡献相互抵消
		a[u][u]=(a[u][u]+1)%Mod,a[v][v]=(a[v][v]+1)%Mod;
		a[u][v]=(a[u][v]-1+Mod)%Mod,a[v][u]=(a[v][u]-1+Mod)%Mod;
	}
	cout<<Det(n-1)<<"\n"; // 删除第 n 行和第 n 列，余子式即生成树数
	return 0;
}
