#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=2e5+5;
int maxw,m,f[N]; // f[j] 为容量上限为 j 时的最大价值
signed main()
{
	ios::sync_with_stdio(false);
	cin.tie(0);cout.tie(0);
	cin>>maxw>>m; // 依次读入背包容量和物品种数，要求 maxw<N
	for(int i=1;i<=m;i++)
	{
		int w,v,cnt;
		cin>>w>>v>>cnt; // 重量（正整数）、价值、可用件数
		cnt=min(cnt,maxw/w); // 超出容量能装下的件数无需拆分
		for(int k=1;cnt;k*=2)
		{
			int t=min(k,cnt);cnt-=t; // 按 1、2、4 等拆分，最后一组取剩余件数
			int a=w*t,b=v*t;
			for(int j=maxw;j>=a;j--) f[j]=max(f[j],f[j-a]+b); // 容量倒序，每组最多选一次
		}
	}
	cout<<f[maxw]<<"\n";
	return 0;
}
