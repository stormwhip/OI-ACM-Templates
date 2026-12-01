#include<bits/stdc++.h>
#define int long long
using namespace std;
void Print(const vector<int> &a,int k,bool mn)
{
    deque<int> q;
    for(int i=0;i<(int)a.size();i++)
    {
        if(!q.empty()&&q.front()<=i-k) q.pop_front(); // 移出窗口的下标
        while(!q.empty()&&(mn?a[q.back()]>=a[i]:a[q.back()]<=a[i]))
            q.pop_back(); // 删除被新元素替代的候选下标
        q.push_back(i);
        if(i>=k-1)
        {
            if(i>k-1) cout<<" ";
            cout<<a[q.front()];
        }
    }
    cout<<"\n";
}
void Solve()
{
    int n,k;
    cin>>n>>k;
    vector<int> a(n);
    for(int &x:a) cin>>x;
    Print(a,k,true);
    Print(a,k,false);
}
signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);cout.tie(0);
    int T;
    cin>>T;
    while(T--) Solve();
    return 0;
}
