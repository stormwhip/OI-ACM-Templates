#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=1e6+5;
struct ScanLine
{
	int y,lx,rx,index;
}line[N];
int t[N*4],sum[N*4],tag[N*4],X[N],n,cnt,num,ans;
bool Cmp(ScanLine a,ScanLine b) // 按扫描事件的 y 坐标升序比较
{
	return a.y<b.y;
}
int Ls(int p) // 返回节点 p 的左儿子编号
{
	return p<<1;
}
int Rs(int p) // 返回节点 p 的右儿子编号
{
	return (p<<1)+1;
}
int GetMid(int pl,int pr) // 求当前区间的中点
{
	return (pl+pr)>>1;
}
void Build(int p,int pl,int pr) // 建立离散坐标上的线段树，记录各节点的实际区间长度
{
	tag[p]=0;
	if(pl==pr)
	{
		t[p]=X[pl+1]-X[pl];
		return;
	}
	int mid=GetMid(pl,pr);
	Build(Ls(p),pl,mid);
	Build(Rs(p),mid+1,pr);
	t[p]=t[Ls(p)]+t[Rs(p)];
}
void PushUp(int p) // 用覆盖次数和子区间覆盖长度更新节点的覆盖长度
{
	if(tag[p]>0) sum[p]=t[p];
	else sum[p]=sum[Ls(p)]+sum[Rs(p)];
}
void Update(int L,int R,int p,int pl,int pr,int d) // 给离散闭区间 [L,R] 的覆盖次数加 d，并维护覆盖长度
{
	if(L<=pl&&pr<=R)
	{
		tag[p]+=d;
		PushUp(p);
		return;
	}
	int mid=GetMid(pl,pr);
	if(L<=mid) Update(L,R,Ls(p),pl,mid,d);
	if(R>mid) Update(L,R,Rs(p),mid+1,pr,d);
	PushUp(p);
}
signed main() // 扫描矩形上下边，累加矩形并的面积
{
	ios::sync_with_stdio(false);
	cin.tie(0);cout.tie(0);
	cin>>n;
	while(n--)
	{
		int x1,y1,x2,y2;
		cin>>x1>>y1>>x2>>y2;
		line[++cnt]={y1,x1,x2,1}; // 经过下边时加入对应的横向区间
		X[cnt]=x1;
		line[++cnt]={y2,x1,x2,-1}; // 经过上边时移除对应的横向区间
		X[cnt]=x2;
	}
	sort(line+1,line+cnt+1,Cmp);
	sort(X+1,X+cnt+1);
	num=unique(X+1,X+cnt+1)-X-1;
	Build(1,1,num-1);
	for(int i=1;i<=cnt;i++)
	{
		int l,r;
		ans+=sum[1]*(line[i].y-line[i-1].y); // 用更新前的覆盖长度乘两次事件之间的高度
		l=lower_bound(X+1,X+num+1,line[i].lx)-X;
		r=lower_bound(X+1,X+num+1,line[i].rx)-X;
		Update(l,r-1,1,1,num-1,line[i].index); // 叶子代表 [X[i],X[i+1])，故更新到 r-1
	}
	cout<<ans<<"\n";
	return 0;
}
