#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=3e6+5;
int n,p,inv[N];
signed main()
{
	ios::sync_with_stdio(false);
	cin.tie(0);cout.tie(0);
	cin>>n>>p; // p 为素数，且 1<=n<p
	inv[1]=1;
	for(int i=2;i<=n;i++) inv[i]=(p-p/i)*inv[p%i]%p; // 由 p=(p/i)*i+p%i 得到逆元递推，p%i 小于 i
	for(int i=1;i<=n;i++) cout<<inv[i]<<"\n";
	return 0;
}
