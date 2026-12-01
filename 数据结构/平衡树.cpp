#include<bits/stdc++.h>
#include<ext/pb_ds/assoc_container.hpp>
#include<ext/pb_ds/tree_policy.hpp>
#define int long long
using namespace std;
using namespace __gnu_pbds;
tree <pair<int,int>,null_type,less<pair<int,int> >,rb_tree_tag,tree_order_statistics_node_update> t;
int n;
signed main() // 用 PBDS 平衡树维护可重复元素及其顺序统计
{
	ios::sync_with_stdio(false);
	cin.tie(0);cout.tie(0);
	cin>>n;
	for(int i=1,id,x;i<=n;i++)
	{
		cin>>id>>x;
		if(id==1) t.insert(make_pair(x,i)); // 插入时附操作编号，区分重复值
		if(id==2) t.erase(t.lower_bound(make_pair(x,0))); // 删除一个 x，题目保证 x 存在
		if(id==3) cout<<t.order_of_key(make_pair(x,0))+1<<"\n"; // 严格小于 x 的元素个数加一即排名
		if(id==4) cout<<t.find_by_order(x-1)->first<<"\n"; // 库接口从 0 开始计数
		if(id==5) cout<<(--t.lower_bound(make_pair(x,0)))->first<<"\n"; // 查询严格小于 x 的最大值
		if(id==6) cout<<t.upper_bound(make_pair(x,INT_MAX))->first<<"\n"; // 跳过所有值等于 x 的元素，查询后继
	}
	return 0;
}
