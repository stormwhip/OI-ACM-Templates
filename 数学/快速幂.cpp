#include<bits/stdc++.h>
#define int long long
using namespace std;
int a,b,Mod;
int Pows(int base,int t) // 递归计算 base 的 t 次幂对 Mod 取模
{
	if(t==0) return 1;
	int x=Pows(base,t/2),cnt=x*x%Mod; // 递归一次求半次幂，再平方
	if(t&1) cnt=cnt*base%Mod; // 指数为奇数时补乘一个 base
	return cnt;
}
signed main()
{
	ios::sync_with_stdio(false);
	cin.tie(0);cout.tie(0);
	cin>>a>>b>>Mod;
	cout<<a<<"^"<<b<<" mod "<<Mod<<"="<<Pows(a,b)<<"\n";
	return 0;
}
