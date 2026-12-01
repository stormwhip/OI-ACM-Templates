#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=1.1e7+5;
int n,k=2,ans,p[2*N],r=1,mid=1;
char s[2*N];
string ch;
signed main()
{
	ios::sync_with_stdio(false);
	cin.tie(0);cout.tie(0);
	cin>>ch;n=ch.size();
	s[0]='&',s[1]='#';
	for(int i=0;i<n;i++) s[k++]=ch[i],s[k++]='#'; // 插入分隔符，将奇偶长度的回文统一处理
	s[k]='@';
	n=k;
	for(int i=1;i<n;i++)
	{
		if(i<r) p[i]=min(p[2*mid-i],r-i+1); // 利用镜像半径初始化，半径先截断到已知右边界
		else p[i]=1;
		while(s[i+p[i]]==s[i-p[i]]) p[i]++; // 沿两侧继续扩展回文
		if(p[i]+i-1>r) r=p[i]+i-1,mid=i; // 更新最靠右的回文边界及其中心
		ans=max(ans,p[i]);
	}
	cout<<ans-1<<"\n"; // 变换串的最大半径减一即原串最长回文长度
	return 0;
}
