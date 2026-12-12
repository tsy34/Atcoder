#include<bits/stdc++.h>
using namespace std;
using ll=long long;
using lll=__int128;
int main(){
    int n; cin>>n;
    vector<ll>a(n),b(n);
    for(int i=0;i<n;i++) cin>>a[i]>>b[i];
    int N=1<<n;
    vector<int>cnt(N);
    for(int s=1;s<N;s++) cnt[s]=cnt[s>>1]+(s&1);
    ll HI=0;
    for(int s=1;s<N;s++){
        ll mn=4e18,sb=0;
        for(int i=0;i<n;i++){
            if(s>>i&1){
                mn=min(mn,a[i]);
                sb+=b[i];
            }
        }
        HI=max(HI,mn*sb);
    }
    ll CAP=HI+1;
    vector<ll>L(N,1),S(N,0),H(N);
    for(int s=1;s<N;s++){
        int low=__builtin_ctz(s),t=s&(s-1);
        if(L[t]>=CAP){
            L[s]=CAP;
        }else{
            lll g=(lll)L[t]/__gcd(L[t],a[low])*a[low];
            L[s]=(g>CAP)?CAP:(ll)g;
        }
    }
    for(int s=1;s<N;s++){
        int low=__builtin_ctz(s);
        S[s]=S[s&(s-1)]+b[low];
    }
    ll lo=1,hi=HI;
    while(lo<hi){
        ll mid=(lo+hi)/2;
        for(int s=1;s<N;s++){
            ll c=(L[s]<=mid)?mid/L[s]:0;
            H[s]=(cnt[s]&1)?c:-c;
        }
        for(int i=0;i<n;i++){
            for(int s=0;s<N;s++){
                if(s>>i&1){
                    H[s]+=H[s^(1<<i)];
                }
            }
        }
        bool ok=1;
        for(int s=1;s<N;s++){
            if(H[s]<S[s]){
                ok=0;
                break;
            }
        }
        if(ok) hi=mid;
        else lo=mid+1;
    }
    cout<<lo;
    return 0;
}
