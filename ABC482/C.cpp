#include<bits/stdc++.h>
using namespace std;
int main(){
    long long H,W;
    int n,q;
    cin>>H>>W>>n>>q;
    vector<int>r(n),c(n);
    for(int i=0;i<n;i++)cin>>r[i]>>c[i];
    sort(r.begin(),r.end());
    sort(c.begin(),c.end());
    while(q--){
        int t;
        cin>>t;
        if(t==1){
            int u,d;
            cin>>u>>d;
            cout<<upper_bound(r.begin(),r.end(),d)-lower_bound(r.begin(),r.end(),u)<<'\n';
        }else{
            int l,rr;
            cin>>l>>rr;
            cout<<upper_bound(c.begin(),c.end(),rr)-lower_bound(c.begin(),c.end(),l)<<'\n';
        }
    }
    return 0;
}
