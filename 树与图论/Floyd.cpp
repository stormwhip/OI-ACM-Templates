#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=1e2+5,INF=0x3f3f3f3f;
int n,m;
int32_t e[N][N],d[N][N];
signed main()
{
	ios::sync_with_stdio(false);
	cin.tie(0);cout.tie(0);
	memset(d,0x3f,sizeof(d)); // 将不可达距离初始化为 INF
	cin>>n>>m;
	for(int i=1;i<=n;i++) d[i][i]=0;
	for(int i=1;i<=m;i++)
	{
		int u,v,len;
		cin>>u>>v>>len;
		d[u][v]=d[v][u]=len; // 按无向边录入，本实现对重边保留最后一次输入
	}
	for(int k=1;k<=n;k++) // k 放在最外层，依次允许新中转点
		for(int i=1;i<=n;i++)
			for(int j=1;j<=n;j++)
				if(d[i][k]!=INF&&d[k][j]!=INF) d[i][j]=min(d[i][j],d[i][k]+d[k][j]); // 两段均可达时，尝试用经过 k 的路径更新
	for(int i=1;i<=n;i++)
	{
		for(int j=1;j<=n;j++) cout<<d[i][j]<<" ";
		cout<<"\n";
	}
	return 0;
}
