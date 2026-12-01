#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=1e3+5;
struct Group
{
	int32_t w,v;
}g[N][N];
int n,m,num[N],dp[N],maxn=INT_MIN;
signed main()
{
	ios::sync_with_stdio(false);
	cin.tie(0);cout.tie(0);
	cin>>m>>n;
	for(int i=1;i<=n;i++)
	{
		int32_t w,v;
		int id;
		cin>>w>>v>>id;
		maxn=max(maxn,id);
		g[id][++num[id]]={w,v};
	}
	for(int i=1;i<=maxn;i++) // 每组至多选一件，保留原值表示跳过本组
		for(int j=m;j>=0;j--) // 容量倒序，使转移使用处理本组前的状态
			for(int k=1;k<=num[i];k++)
				if(j>=g[i][k].w) dp[j]=max(dp[j],dp[j-g[i][k].w]+g[i][k].v);
	cout<<dp[m]<<"\n";
	return 0;
}
