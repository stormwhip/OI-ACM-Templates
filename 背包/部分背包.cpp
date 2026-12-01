#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=1e2+5;
struct Gold
{
	double value;
	int k;
}a[N];
double ans;
int n,maxv;
bool Cmp(Gold x,Gold y) // 按单位重量价值降序排列
{
	if(x.value!=y.value) return x.value>y.value;
	return x.k>y.k;
}
signed main()
{
	ios::sync_with_stdio(false);
	cin.tie(0);cout.tie(0);
	cin>>n>>maxv;
	for(int i=1;i<=n;i++)
	{
		int m,v;
		cin>>m>>v;
		a[i].k=m;
		a[i].value=1.0*v/m; // 单位重量的价值
	}
	sort(a+1,a+n+1,Cmp);
	for(int i=1;i<=n;i++)
	{
		if(maxv>=a[i].k)
		{
			maxv-=a[i].k;
			ans+=a[i].k*a[i].value;
		}
		else
		{
			ans+=a[i].value*maxv; // 剩余容量装不下整件时，按比例取最后一件
			break;
		}
	}
	cout<<fixed<<setprecision(2)<<ans;
	return 0;
}
