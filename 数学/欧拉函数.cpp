#include<bits/stdc++.h>
#define int long long
using namespace std;
vector<int> Phi(int n)
{
    vector<int> phi(n+1),p;
    phi[1]=1;
    for(int i=2;i<=n;i++)
    {
        if(!phi[i]) p.push_back(i),phi[i]=i-1;
        for(int x:p)
        {
            if(x>n/i) break;
            if(i%x==0)
            {
                phi[i*x]=phi[i]*x;
                break;
            }
            phi[i*x]=phi[i]*(x-1);
        }
    }
    return phi;
}
signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);cout.tie(0);
    int T,n=1;
    cin>>T;
    vector<int> a(T);
    for(int &x:a) cin>>x,n=max(n,x);
    vector<int> phi=Phi(n);
    for(int x:a) cout<<phi[x]<<"\n";
    return 0;
}
