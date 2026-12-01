#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=2e6+5,K=21;
int32_t a[N],f[N][K];
int n,m;
int Query(int l,int r) // 用两个长度为 2^k 的区间求 [l,r] 的最大值下标
{
	int k=__lg(r-l+1);
	return a[f[l][k]]>a[f[r-(1<<k)+1][k]]?f[l][k]:f[r-(1<<k)+1][k];
}
signed main() // 构建 ST 表，回答静态区间最大值查询
{
	ios::sync_with_stdio(false);
	cin.tie(0);cout.tie(0);
	cin>>n>>m;
	for(int i=1;i<=n;i++) cin>>a[i];
	for(int i=1;i<=n;i++) f[i][0]=i; // f[i][d] 存从 i 开始、长度为 2^d 的区间最大值下标
	for(int d=1;d<K&&(1LL<<d)<=n;d++) // 由左右两个等长子区间合并
		for(int i=1;i+(1<<d)-1<=n;i++) f[i][d]=a[f[i][d-1]]>a[f[i+(1<<(d-1))][d-1]]?f[i][d-1]:f[i+(1<<(d-1))][d-1];
	for(int i=1;i<=m;i++)
	{
		int l,r;
		cin>>l>>r;
		cout<<a[Query(l,r)]<<"\n";
	}
	return 0;
}
