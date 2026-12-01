#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=3e6+5;
int32_t t[N][62],cnt[N];
int n,q,tot;
int GetId(char c) // 把数字、大小写字母映射到 0 至 61
{
	if(isdigit(c)) return c-'0';
	if(islower(c)) return c-'a'+10;
	return c-'A'+36;
}
void Init() // 清空上一组使用过的节点和计数
{
	if(tot==0) return;
	for(int i=0;i<=tot;i++)
		for(int j=0;j<62;j++) t[i][j]=0,cnt[i]=0;
	tot=0;
}
void Insert(const string &s) // 插入字符串，并累加路径上各前缀的出现次数
{
	int rt=0;
	int n=s.size();
	for(int i=0;i<n;i++)
	{
		int id=GetId(s[i]);
		if(!t[rt][id]) t[rt][id]=++tot;
		cnt[rt]++;
		rt=t[rt][id];
	}
	cnt[rt]++;
}
int Query(const string &s) // 返回以 s 为前缀的已插入字符串个数
{
	int rt=0;
	int n=s.size();
	for(int i=0;i<n;i++)
	{
		int id=GetId(s[i]);
		if(!t[rt][id]) return 0;
		rt=t[rt][id];
	}
	return cnt[rt];
}
void Solve() // 处理一组插入和前缀计数查询
{
	Init();
	cin>>n>>q;
	string s;
	while(n--)
	{
		cin>>s;
		Insert(s);
	}
	while(q--)
	{
		cin>>s;
		cout<<Query(s)<<"\n";
	}
}
signed main() // 读入测试组数并逐组处理
{
	ios::sync_with_stdio(false);
	cin.tie(0);cout.tie(0);
	int T;
	cin>>T;
	while(T--) Solve();
	return 0;
}
