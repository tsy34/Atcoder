#include<bits/stdc++.h>
using namespace std;
int main(){
    int n,k;
    cin>>n>>k;
    int ans=0,prev;
    cin>>prev;
    if(prev==k) ans++;
    for(int i=1;i<n;i++){
        int x;
        cin>>x;
        if(x==k) ans++;
        if(min(prev,x)<k&&k<max(prev,x)) ans++;
        prev=x;
    }
    cout<<ans;
    return 0;
}
