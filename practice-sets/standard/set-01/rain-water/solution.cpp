#include<bits/stdc++.h>
using namespace std;
#define f first
#define s second
#define ll long long
int main()
{
    int t;
    cin>>t;
    while(t--)
    {
        int n;
        cin>>n;
        vector<int> v(n);
        int l =INT_MIN,r=INT_MIN;
        vector<pair<int,int> > p(n);
        for(int i =0;i<n;i++)
        {
            cin>>v[i];
        }
        for(int i =0;i<n;i++)
        {
            if(l>v[i])
            {
                p[i].f = l;
            }
            else{
                p[i].f = -1;
            }
            l= max(l,v[i]);
        }
        for(int i =n-1;i>=0;i--)
        {
            if(r>v[i])
            {
                p[i].s= r;
            }
            else{
                p[i].s= -1;
            }
            r= max(r,v[i]);
        }
            ll ans = 0;
            for(int i =0;i<n;i++)
            {
                if(p[i].f==-1||p[i].s==-1)
                {
                    continue;
                }
                ans+= (min(p[i].f,p[i].s)-v[i]);
            }
                cout<<ans<<endl;
    }
}
