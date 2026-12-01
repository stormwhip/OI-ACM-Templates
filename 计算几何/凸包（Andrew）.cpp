#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=2e5+5;
struct Point
{
	double x,y;
	bool operator < (const Point &b) const {return x==b.x?y<b.y:x<b.x;}
	bool operator == (const Point &b) const {return x==b.x&&y==b.y;}
}a[N],st[N*2];
int n,top;
double Cross(Point a,Point b,Point c) // AB 与 AC 的叉积，正数表示向左转
{
	return (b.x-a.x)*(c.y-a.y)-(b.y-a.y)*(c.x-a.x);
}
double Dis(Point a,Point b)
{
	return hypot(a.x-b.x,a.y-b.y);
}
signed main()
{
	ios::sync_with_stdio(false);
	cin.tie(0);cout.tie(0);
	cin>>n;
	for(int i=1;i<=n;i++) cin>>a[i].x>>a[i].y;
	sort(a+1,a+n+1);n=unique(a+1,a+n+1)-a-1; // 重合点只保留一次
	if(n==1) {cout<<fixed<<setprecision(2)<<0.0<<"\n";return 0;}
	for(int i=1;i<=n;i++)
	{
		while(top>=2&&Cross(st[top-1],st[top],a[i])<=0) top--; // 去掉右转和共线的中间点
		st[++top]=a[i];
	}
	int k=top;
	for(int i=n-1;i>=1;i--)
	{
		while(top>k&&Cross(st[top-1],st[top],a[i])<=0) top--;
		st[++top]=a[i];
	}
	double ans=0;
	for(int i=2;i<=top;i++) ans+=Dis(st[i-1],st[i]); // 末点与起点相同
	cout<<fixed<<setprecision(2)<<ans<<"\n";
	return 0;
}
