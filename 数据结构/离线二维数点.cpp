#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=2e6+5;
struct Node
{
	int x,id,val;
};
int f[N],ans[N],n,m,a[N];
vector <Node> v[N];
int Lowbit(int i) // 取 i 的二进制最低有效 1 所对应的值
{
	return i&(-i);
}
void Add(int x) // 把值 x 的出现次数加一
{
	for(int i=x;i<=N-5;i+=Lowbit(i)) f[i]++;
}
int Query(int x) // 查询已加入的元素中值不超过 x 的个数
{
	int ans=0;
	for(int i=x;i>=1;i-=Lowbit(i)) ans+=f[i];
	return ans;
}
signed main() // 按下标扫描，用树状数组回答离线区间计数
{
	ios::sync_with_stdio(false);
	cin.tie(0);cout.tie(0);
	cin>>n>>m;
	for(int i=1;i<=n;i++) cin>>a[i];
	for(int i=1;i<=m;i++)
	{
		int l,r,x;
		cin>>l>>r>>x;
		v[l-1].push_back({x,i,-1}); // 区间计数拆成前缀 r 减去前缀 l-1
		v[r].push_back({x,i,1});
	}
	for(int i=1;i<=n;i++)
	{
		Add(a[i]); // 加入当前位置后，处理以 i 为右端点的前缀询问
		for(int j=0;j<v[i].size();j++) ans[v[i][j].id]+=v[i][j].val*Query(v[i][j].x);
	}
	for(int i=1;i<=m;i++) cout<<ans[i]<<"\n";
	return 0;
}
