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
int Sgn(double x) {return x>eps?1:(x<-eps?-1:0);}
double Dot(Point a,Point b) {return a.x*b.x+a.y*b.y;} // 点积
double Cross(Point a,Point b) {return a.x*b.y-a.y*b.x;} // 叉积
bool OnSegment(Point p,Point a,Point b)
{
	return Sgn(Cross(p-a,b-a))==0&&Sgn(Dot(p-a,p-b))<=0;
}
bool Intersect(Point a,Point b,Point c,Point d) // 相交包含端点接触、共线重叠和退化线段
{
	int x=Sgn(Cross(b-a,c-a)),y=Sgn(Cross(b-a,d-a));
	int z=Sgn(Cross(d-c,a-c)),w=Sgn(Cross(d-c,b-c));
	if(x*y<0&&z*w<0) return 1;
	return OnSegment(c,a,b)||OnSegment(d,a,b)||OnSegment(a,c,d)||OnSegment(b,c,d);
}
double DistanceLine(Point p,Point a,Point b) // 点到直线距离；a、b 必须不同
{
	return abs(Cross(b-a,p-a))/hypot(b.x-a.x,b.y-a.y);
}
double Area(vector<Point> &a) // 多边形顶点按顺序给出，返回面积
{
	double s=0;int n=a.size();
	for(int i=0;i<n;i++) s+=Cross(a[i],a[(i+1)%n]);
	return abs(s)/2;
}
signed main() // 每次读入两条线段的四个端点，输出是否相交
{
	ios::sync_with_stdio(false);
	cin.tie(0);cout.tie(0);
	int T;cin>>T;
	while(T--)
	{
		Point a,b,c,d;
		cin>>a.x>>a.y>>b.x>>b.y>>c.x>>c.y>>d.x>>d.y;
		cout<<(Intersect(a,b,c,d)?"YES":"NO")<<"\n";
	}
	return 0;
}
