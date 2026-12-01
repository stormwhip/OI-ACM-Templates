#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=3e5+10;
struct Node
{
	int32_t val;
	bool same;
}tr[N<<2];
int32_t a[N],qc;
int n,ql,qr;
void Build(int u,int L,int R) // 建立线段树，记录每个区间是否等值及其值
{
	if(L==R)
	{
		tr[u]={a[L],1};
		return;
	}
	int mid=(L+R)>>1,ls=u<<1,rs=ls|1;
	Build(ls,L,mid),Build(rs,mid+1,R);
	if(tr[ls].same&&tr[rs].same&&tr[ls].val==tr[rs].val) tr[u]=tr[ls];
}
int Assign(int u,int L,int R) // 将 [ql,qr] 赋为 qc，返回原先已等于 qc 的元素个数
{
	if(tr[u].same)
	{
		if(tr[u].val==qc) return min(R,qr)-max(L,ql)+1; // 等值区间已是目标值，直接计交集长度
		if(ql<=L&&R<=qr)
		{
			tr[u].val=qc;
			return 0;
		}
		tr[u].same=0,tr[u<<1]=tr[u<<1|1]={tr[u].val,1}; // 部分覆盖时把等值状态下传到两个子区间
	}
	int mid=(L+R)>>1,ls=u<<1,rs=ls|1,ans=0;
	if(ql<=mid) ans+=Assign(ls,L,mid);
	if(qr>mid) ans+=Assign(rs,mid+1,R);
	if(ql<=L&&R<=qr) tr[u]={qc,1};
	else if(tr[ls].same&&tr[rs].same&&tr[ls].val==tr[rs].val) tr[u]=tr[ls];
	return ans;
}
signed main() // 读入序列，依次执行区间赋值并输出原值等于 qc 的个数
{
	ios::sync_with_stdio(false);
	cin.tie(0);cout.tie(0);
	cin>>n;
	for(int i=1;i<=n;i++) cin>>a[i];
	Build(1,1,n);
	for(int i=1;i<=n;i++) cin>>ql>>qr>>qc,cout<<Assign(1,1,n)<<"\n";
	return 0;
}
