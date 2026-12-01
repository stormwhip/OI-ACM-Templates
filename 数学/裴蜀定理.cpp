#include<bits/stdc++.h>
#define int long long
using namespace std;
int n,ans,t;
signed main()
{
	ios::sync_with_stdio(false);
	cin.tie(0);cout.tie(0);
	cin>>n;
	for(int i=1;i<=n;i++)
	{
		cin>>t;t=abs(t);
		ans=__gcd(ans,t); // 所有整数线性组合能取到的最小正数是这些数的最大公约数
	}
	cout<<ans;
	return 0;
}
