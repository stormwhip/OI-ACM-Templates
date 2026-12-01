#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=1e6+5;
string a,b;
int kmp[N],la,lb,j;
signed main()
{
	ios::sync_with_stdio(false);
	cin.tie(0);cout.tie(0);
	cin>>a;a='@'+a;la=a.size()-1;
	cin>>b;b='@'+b;lb=b.size()-1;
	for(int i=2;i<=lb;i++) // 构造模式串的前缀函数，kmp[i] 为最长相等真前后缀的长度
	{
		while(j&&b[i]!=b[j+1]) j=kmp[j]; // 失配时退到下一段候选前缀
		if(b[i]==b[j+1]) j++;
		kmp[i]=j;
	}
	j=0;
	for(int i=1;i<=la;i++) // 用已构造的前缀函数扫描文本串
	{
		while(j&&a[i]!=b[j+1]) j=kmp[j];
		if(a[i]==b[j+1]) j++;
		if(j==lb) cout<<i-lb+1<<"\n",j=kmp[j]; // 匹配后回退，允许统计重叠匹配
	}
	for(int i=1;i<=lb;i++) cout<<kmp[i]<<" ";
	cout<<"\n";
	return 0;
}
