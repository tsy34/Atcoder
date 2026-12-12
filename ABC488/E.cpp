#include<bits/stdc++.h>
using namespace std;
using ll=long long;
const int N=100005;
ll n,k,a[N],pre[N],bit[N],B[N],srt[N];
void update(int x){
    for(;x<=n+1;x+=x&-x) bit[x]++;
}
int query(int x){
    int ret=0;
    for(;x;x-=x&-x) ret+=bit[x];
    return ret;
}
bool ok(ll m){
    for(int t=0;t<=n;t++) B[t]=pre[t]-m*t;
    memcpy(srt,B,(n+1)*8);
    sort(srt,srt+n+1);
    memset(bit,0,(n+2)*8);
    ll cnt=0;
    for(int j=0;j<=n;j++){
        int p=lower_bound(srt,srt+n+1,B[j])-srt+1;
        cnt+=j-query(p);
        if(cnt>=k) return 0;
        update(p);
    }
    return 1;
}
int main(){
    cin>>n>>k;
    for(int i=1;i<=n;i++){
        cin>>a[i];
        pre[i]=pre[i-1]+a[i];
    }
    ll l=1,r=1e9,ans=1;
    while(l<=r){
        ll mid=l+(r-l)/2;
        if(ok(mid)) ans=mid,l=mid+1;
        else r=mid-1;
    }
    cout<<ans;
    return 0;
}
