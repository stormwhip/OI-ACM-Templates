#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=3e6+10;
int32_t a[N],f[N];
int n;
stack <int32_t> s;
signed main() // 求每个元素右侧第一个严格更大的元素下标
{
	ios::sync_with_stdio(false);
	cin.tie(0);cout.tie(0);
	cin>>n;
	for(int i=1;i<=n;i++) cin>>a[i];
	for(int i=n;i>=1;i--) // 从右向左扫描，栈中保存候选下标
	{
		while(!s.empty()&&a[s.top()]<=a[i]) s.pop(); // 弹出不大于当前值的候选，剩余栈顶即答案
		if(s.empty()) f[i]=0; // 右侧无更大元素时记为 0
		else f[i]=s.top();
		s.push(i);
	}
	for(int i=1;i<=n;i++) cout<<f[i]<<" ";
	return 0;
}
