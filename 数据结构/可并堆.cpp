#include<bits/stdc++.h>
#include<ext/pb_ds/priority_queue.hpp>
#define int long long
#define P __gnu_pbds
using namespace std;
const int N=1e5+5;
int T,m,n,f[N];
bool d[N];
P::priority_queue <pair<int,int>,greater<pair<int,int> > > p[N]; // 先比权值再比编号，等权时编号小的先出堆
int F(int t) // 查找元素所属堆的并查集代表元，并压缩路径
{
	if(f[t]==t) return t;
	return f[t]=F(f[t]);
}
signed main() // 初始化单元素堆，处理合并和删除堆顶
{
	ios::sync_with_stdio(false);
	cin.tie(0);cout.tie(0);
	cin>>n>>m;
	for(int i=1;i<=n;i++)
	{
		int x;
		cin>>x;
		p[i].push(make_pair(x,i));
		f[i]=i;
	}
	while(m--)
	{
		int op,x,y;
		cin>>op>>x;
		if(op==1)
		{
			cin>>y;
			if(d[x]||d[y]) continue;
			int fx=F(x),fy=F(y);
			if(fx==fy) continue;
			f[fx]=fy;
			p[fy].join(p[fx]); // 把 fx 的堆并入 fy
		}
		else
		{
			if(d[x])
			{
				cout<<"-1\n";
				continue;
			}
			int fx=F(x);
			pair<int,int> t=p[fx].top();
			p[fx].pop();
			d[t.second]=1; // 标记实际被弹出的元素编号
			cout<<t.first<<"\n";
		}
	}
	return 0;
}
