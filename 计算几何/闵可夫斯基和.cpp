#include<bits/stdc++.h>
#define int long long
using namespace std;
struct Point
{
	int x,y;
	bool operator < (const Point &b) const {return x==b.x?y<b.y:x<b.x;}
	bool operator == (const Point &b) const {return x==b.x&&y==b.y;}
	Point operator + (Point b) const {return {x+b.x,y+b.y};}
	Point operator - (Point b) const {return {x-b.x,y-b.y};}
};
__int128 Cross(Point a,Point b) {return (__int128)a.x*b.y-(__int128)a.y*b.x;}
vector<Point> Hull(vector<Point> a) // 严格凸包，逆时针，去掉共线中间点
{
	sort(a.begin(),a.end());a.erase(unique(a.begin(),a.end()),a.end());
	if(a.size()<=1) return a;
	vector<Point> s;
	for(auto p:a)
	{
		while(s.size()>=2&&Cross(s.back()-s[s.size()-2],p-s.back())<=0) s.pop_back();
		s.push_back(p);
	}
	int k=s.size();
	for(int i=(int)a.size()-2;i>=0;i--)
	{
		while((int)s.size()>k&&Cross(s.back()-s[s.size()-2],a[i]-s.back())<=0) s.pop_back();
		s.push_back(a[i]);
	}
	s.pop_back();return s;
}
void Rotate(vector<Point> &a) // 最低点作为起点，边向量按极角顺序排列
{
	int k=0;
	for(int i=1;i<(int)a.size();i++) if(make_pair(a[i].y,a[i].x)<make_pair(a[k].y,a[k].x)) k=i;
	rotate(a.begin(),a.begin()+k,a.end());
}
vector<Point> Minkowski(vector<Point> a,vector<Point> b)
{
	a=Hull(a);b=Hull(b);
	if(a.size()<=2||b.size()<=2) // 点或线段退化时直接对顶点两两求和
	{
		vector<Point> c;
		for(auto x:a) for(auto y:b) c.push_back(x+y);
		return Hull(c);
	}
	Rotate(a);Rotate(b);int n=a.size(),m=b.size();
	vector<Point> c;Point p=a[0]+b[0];int i=0,j=0;
	while(i<n||j<m)
	{
		c.push_back(p);
		if(i==n) p=p+(b[(j+1)%m]-b[j]),j++;
		else if(j==m) p=p+(a[(i+1)%n]-a[i]),i++;
		else
		{
			Point x=a[(i+1)%n]-a[i],y=b[(j+1)%m]-b[j];
			__int128 z=Cross(x,y);
			if(z>=0) p=p+x,i++; // 两条边平行同向时一起加入
			if(z<=0) p=p+y,j++;
		}
	}
	return Hull(c); // 清除共线点，统一从字典序最小点开始
}
signed main()
{
	ios::sync_with_stdio(false);
	cin.tie(0);cout.tie(0);
	int n,m;cin>>n>>m;vector<Point> a(n),b(m);
	for(auto &p:a) cin>>p.x>>p.y;
	for(auto &p:b) cin>>p.x>>p.y;
	vector<Point> c=Minkowski(a,b);
	cout<<c.size()<<"\n";
	for(auto p:c) cout<<p.x<<" "<<p.y<<"\n";
	return 0;
}
