#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=1e3+5;
int maxw,m,f[N],v[N],w[N]; // f[j] 为容量上限为 j 时的最大价值
signed main()
{
	ios::sync_with_stdio(false);
	cin.tie(0);cout.tie(0);
	cin>>maxw>>m;
	for(int i=1;i<=m;i++) cin>>w[i]>>v[i];
	for(int i=1;i<=m;i++)
		for(int j=maxw;j>=w[i];j--) f[j]=max(f[j],f[j-w[i]]+v[i]); // 容量倒序，保证每件物品最多选一次
	cout<<f[maxw]<<"\n";
	return 0;
}
