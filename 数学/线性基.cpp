#include<bits/stdc++.h>
#define int long long
using namespace std;
const int B=62;
int n,p[B+1];
void Insert(int x) // 从高位向低位消元，p[i] 的最高位为 i
{
	for(int i=B;i>=0;i--)
	{
		if(!(x>>i&1)) continue;
		if(!p[i]) return p[i]=x,void();
		x^=p[i];
	}
}
int Query() // 尽可能让答案的每一位为 1
{
	int ans=0;
	for(int i=B;i>=0;i--) ans=max(ans,ans^p[i]);
	return ans;
}
signed main()
{
	ios::sync_with_stdio(false);
	cin.tie(0);cout.tie(0);
	cin>>n;
	for(int i=1,x;i<=n;i++) cin>>x,Insert(x);
	cout<<Query()<<"\n";
	return 0;
}
