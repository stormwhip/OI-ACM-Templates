#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=1e4+5;
int root[N],n,m;
int Find(int x) // 查找 x 的集合代表元，并压缩路径
{
	if(root[x]==x) return x;
	return root[x]=Find(root[x]);
}
void Update(int x,int y) // 将 x 所在集合合并到 y 所在集合
{
	int rx=Find(x),ry=Find(y);
	if(rx!=ry) root[rx]=root[ry];
}
bool Query(int x,int y) // 判断 x 和 y 是否属于同一集合
{
	return root[Find(x)]==root[Find(y)];
}
signed main() // 初始化并查集，处理合并和连通性查询
{
	ios::sync_with_stdio(false);
	cin.tie(0);cout.tie(0);
	cin>>n>>m;
	for(int i=1;i<=n;i++) root[i]=i;
	for(int i=1;i<=m;i++)
	{
		int x,y,z;
		cin>>z>>x>>y;
		if(z==1) Update(x,y);
		else cout<<Query(x,y)<<"\n";
	}
	return 0;
}
