#include<bits/stdc++.h>
using namespace std;
using ll=long long;
const ll mod=998244353;
ll ksm(ll b,ll e,ll m){
    ll r=1%m; b%=m;
    while(e){
        if(e&1) r=(__int128)r*b%m;
        b=(__int128)b*b%m;
        e>>=1;
    }
    return r;
}
ll phi(ll m){
    ll r=m,x=m;
    for(ll p=2;p*p<=x;p++){
        if(x%p==0){
            while(x%p==0) x/=p;
            r-=r/p;
        }
    }
    if(x>1) r-=r/x;
    return r;
}
ll ord(ll m){
    ll d=phi(m),x=d;
    for(ll p=2;p*p<=x;p++){
        if(x%p==0){
            while(x%p==0) x/=p;
            while(d%p==0&&ksm(10,d/p,m)==1) d/=p;
        }
    }
    if(x>1) while(d%x==0&&ksm(10,d/x,m)==1) d/=x;
    return d;
}
int main(){
    ll A,B,K; cin>>A>>B>>K;
    if(A%2==0||A%5==0){
        puts("-1");
        return 0;
    }
    ll dA=ord(A),L;
    if(B%2==0||B%5==0){
        L=K*dA;
    }else{
        ll dB=ord(B),g=__gcd(dA,dB);
        ll L0=dA/g*dB;
        if(L0==dA){
            puts("-1");
            return 0;
        }
        ll lo=1,hi=2*K*dA+10;
        while(lo<hi){
            ll mid=lo+(hi-lo)/2;
            ll c=mid/dA-mid/L0;
            if(c>=K) hi=mid;
            else lo=mid+1;
        }
        L=lo;
    }
    cout<<(ksm(10,L,mod)-1+mod)%mod;
    return 0;
}
