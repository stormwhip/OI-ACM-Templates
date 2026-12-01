#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=1e8+5;
bitset <N> isprime;
vector <int32_t> p;
int n,q,l;
void Solve() // 筛出不超过 n 的素数，按升序存入 p
{
	isprime.set();
	isprime[0]=isprime[1]=0;
	for(int i=2;i<=n;i++)
	{
		if(isprime[i]) p.push_back(i),l++; // 未被标记的 i 是素数
		for(int j=0;j<l&&i*p[j]<=n;j++)
		{
			isprime[i*p[j]]=0;
			if(i%p[j]==0) break; // 到 i 的最小质因子时停止，每个合数只被筛一次
		}
	}
}
signed main()
{
	ios::sync_with_stdio(false);
	cin.tie(0);cout.tie(0);
	cin>>n>>q;
	Solve();
	while(q--)
	{
		int x;
		cin>>x;
		cout<<p[x-1]<<"\n";
	}
	return 0;
}
