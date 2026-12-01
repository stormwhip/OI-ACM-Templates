#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=1e6+5;
int z[N];
signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);cout.tie(0);
    string s;
    cin>>s;
    int n=s.size(),l=0,r=0;
    z[0]=n;
    for(int i=1;i<n;i++)
    {
        if(i<=r) z[i]=min(r-i+1,z[i-l]); // 鍊熺敤宸茬煡鍖归厤鍖洪棿
        while(i+z[i]<n&&s[z[i]]==s[i+z[i]]) z[i]++;
        if(i+z[i]-1>r) l=i,r=i+z[i]-1;
    }
    for(int i=0;i<n;i++) cout<<z[i]<<" ";
    cout<<"\n";
    return 0;
}
