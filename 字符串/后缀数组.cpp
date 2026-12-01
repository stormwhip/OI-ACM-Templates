#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=1e6+5;
int n,sa[N],rk[N],tmp[N],id[N],cnt[N];
string s;
signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);cout.tie(0);
    cin>>s;n=s.size();s=" "+s;
    int m=256;
    for(int i=1;i<=n;i++) cnt[rk[i]=(unsigned char)s[i]]++;
    for(int i=1;i<=m;i++) cnt[i]+=cnt[i-1];
    for(int i=n;i>=1;i--) sa[cnt[rk[i]]--]=i;
    for(int k=1;k<n;k<<=1)
    {
        int p=0;
        for(int i=n-k+1;i<=n;i++) id[++p]=i;
        for(int i=1;i<=n;i++) if(sa[i]>k) id[++p]=sa[i]-k;
        fill(cnt,cnt+m+1,0);
        for(int i=1;i<=n;i++) cnt[rk[id[i]]]++;
        for(int i=1;i<=m;i++) cnt[i]+=cnt[i-1];
        for(int i=n;i>=1;i--) sa[cnt[rk[id[i]]]--]=id[i];
        p=0;
        for(int i=1;i<=n;i++)
        {
            int a=sa[i],b=sa[i-1];
            // 姣旇緝鍓嶅崐娈靛拰鍚庡崐娈电殑鎺掑悕锛岃秺鐣岀殑鎺掑悕瑙嗕负 0
            if(i==1||rk[a]!=rk[b]||
               (a+k<=n?rk[a+k]:0)!=(b+k<=n?rk[b+k]:0)) p++;
            tmp[a]=p;
        }
        for(int i=1;i<=n;i++) rk[i]=tmp[i];
        m=p;if(p==n) break;
    }
    for(int i=1;i<=n;i++) cout<<sa[i]<<" \n"[i==n];
    return 0;
}
