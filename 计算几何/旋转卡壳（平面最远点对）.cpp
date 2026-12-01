#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=2e5+5;
struct Point
{
	int x,y;
	bool operator < (const Point &b) const {return x==b.x?y<b.y:x<b.x;}
	bool operator == (const Point &b) const {return x==b.x&&y==b.y;}
}a[N],st[N*2];
int n,top;
__int128 Cross(Point a,Point b,Point c)
{
	return (__int128)(b.x-a.x)*(c.y-a.y)-(__int128)(b.y-a.y)*(c.x-a.x);
}
__int128 Dis(Point a,Point b)
{
	return (__int128)(a.x-b.x)*(a.x-b.x)+(__int128)(a.y-b.y)*(a.y-b.y);
}
void Print(__int128 x) // 距离平方可能超过 long long
{
	if(x>=10) Print(x/10);
	cout<<(int)(x%10);
}
signed main()
{
	ios::sync_with_stdio(false);
	cin.tie(0);cout.tie(0);
	cin>>n;
	for(int i=1;i<=n;i++) cin>>a[i].x>>a[i].y;
	sort(a+1,a+n+1);n=unique(a+1,a+n+1)-a-1;
	if(n==1) {cout<<0<<"\n";return 0;}
	for(int i=1;i<=n;i++)
	{
		while(top>=2&&Cross(st[top-1],st[top],a[i])<=0) top--;
		st[++top]=a[i];
	}
	int k=top;
	for(int i=n-1;i>=1;i--)
	{
		while(top>k&&Cross(st[top-1],st[top],a[i])<=0) top--;
		st[++top]=a[i];
	}
	top--; // 去掉重复的起点，凸包下标为 1 到 top
	if(top==2) {Print(Dis(st[1],st[2]));cout<<"\n";return 0;}
	int j=2;__int128 ans=0;
	for(int i=1;i<=top;i++)
	{
		int ni=i%top+1;
		while(Cross(st[i],st[ni],st[j%top+1])>Cross(st[i],st[ni],st[j])) j=j%top+1;
		ans=max(ans,max(Dis(st[i],st[j]),Dis(st[ni],st[j]))); // 同时检查边的两个端点
	}
	Print(ans);cout<<"\n";
	return 0;
}
