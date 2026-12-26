#include<bits/stdc++.h>
using namespace std;
using ll=long long;
const int N=2e5+5;
int dl[N],cnt[N];
int main(){
    int n,k; cin>>n>>k;
    int head=0,tail=0;
    ll act=0,ans=0;
    for(int i=0;i<n;i++){
        ll a; cin>>a;
        while(head<tail&&dl[head]<i){
            act-=cnt[head];
            head++;
        }
        if(act>a){
            ll rem=act-a;
            while(rem>0){
                ll take=rem<cnt[head]?rem:cnt[head];
                cnt[head]-=(int)take;
                rem-=take;
                act-=take;
                if(cnt[head]==0)head++;
            }
        }else if(act<a){
            ll add=a-act;
            dl[tail]=i+k-1;
            cnt[tail]=(int)add;
            tail++;
            act+=add;
            ans+=add;
        }
    }
    cout<<ans;
    return 0;
}
