#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=1e6+5;
int n,m,a[N];
int Find(int x)
{
    int l=1,r=n+1; // n+1 表示没有满足 a[i]>=x 的位置
    while(l<r)
    {
        int mid=l+(r-l)/2;
        if(a[mid]>=x) r=mid; // mid 可行，继续寻找更靠左的位置
        else l=mid+1;
    }
    if(l<=n&&a[l]==x) return l;
    return -1;
}
signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);cout.tie(0);
    cin>>n>>m;
    for(int i=1;i<=n;i++) cin>>a[i];
    while(m--)
    {
        int x;
        cin>>x;
        cout<<Find(x)<<" ";
    }
    cout<<"\n";
    return 0;
}
