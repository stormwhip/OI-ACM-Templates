#include<bits/stdc++.h>
#define int long long
using namespace std;
const double eps=1e-9;
struct Point
{
	double x,y;
	Point operator + (Point b) const {return {x+b.x,y+b.y};}
	Point operator - (Point b) const {return {x-b.x,y-b.y};}
	Point operator * (double k) const {return {x*k,y*k};}
};
double Cross(Point a,Point b) {return a.x*b.y-a.y*b.x;}
vector<Point> Cut(vector<Point> p,Point a,Point b) // 保留有向直线 a 到 b 左侧，含边界
{
	vector<Point> q;int n=p.size();
	for(int i=0;i<n;i++)
	{
		Point x=p[i],y=p[(i+1)%n];
		double dx=Cross(b-a,x-a),dy=Cross(b-a,y-a);
		bool inx=dx>=-eps,iny=dy>=-eps;
		if(inx) q.push_back(x);
		if(inx!=iny) q.push_back(x+(y-x)*(dx/(dx-dy))); // 边与裁剪直线相交
	}
	return q;
}
double Area(vector<Point> p)
{
	double ans=0;int n=p.size();
	for(int i=0;i<n;i++) ans+=Cross(p[i],p[(i+1)%n]);
	return abs(ans)/2;
}
signed main()
{
	ios::sync_with_stdio(false);
	cin.tie(0);cout.tie(0);
	int n;double xl,yl,xr,yr;cin>>n>>xl>>yl>>xr>>yr;
	vector<Point> p={{xl,yl},{xr,yl},{xr,yr},{xl,yr}}; // 初始矩形必须包含所需交集
	for(int i=1;i<=n;i++)
	{
		Point a,b;cin>>a.x>>a.y>>b.x>>b.y;
		p=Cut(p,a,b); // 每次用一个半平面裁剪当前凸多边形
	}
	cout<<fixed<<setprecision(6)<<Area(p)<<"\n";
	return 0;
}
