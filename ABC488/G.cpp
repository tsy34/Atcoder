#include<bits/stdc++.h>
using namespace std;
using ll=long long;
using lll=__int128;
using ld=long double;
const ll mod=998244353;
ll fl(ll n,ll a,ll b,ll c,ld sa){
    ld gd=((ld)n*sa+(ld)b)/(ld)c;
    ll g=(ll)floorl(gd);
    for(int it=0;it<4;it++){
        lll x=(lll)g*c-b;
        if(x>0&&(lll)x*x>(lll)a*n*n) g--;
        else break;
    }
    for(int it=0;it<4;it++){
        lll x=(lll)(g+1)*c-b;
        if(x<=0||(lll)x*x<=(lll)a*n*n) g++;
        else break;
    }
    return g;
}
int main(){
    int t; cin>>t;
    while(t--){
        ll n,a; cin>>n>>a;
        ll rt=(ll)sqrtl((ld)a);
        while((lll)(rt+1)*(rt+1)<=(lll)a) rt++;
        while((lll)rt*rt>(lll)a) rt--;
        if((lll)rt*rt==(lll)a){
            ll t=(n%mod)*((n+1)%mod)%mod*((mod+1)/2)%mod;
            cout<<t*(rt%mod)%mod<<'\n';
            continue;
        }
        ld sa=sqrtl((ld)a);
        ll b=0,c=1,cur=n,ans=0,sg=1;
        while(cur>0){
            ll q=fl(1,a,b,c,sa);
            ll Tn=(cur%mod)*((cur+1)%mod)%mod*((mod+1)/2)%mod;
            ans=(ans+sg*((q%mod)*Tn%mod))%mod;
            ll s=b-q*c;
            ll m=fl(cur,a,cur*s,c,sa);
            ans=(ans+sg*((cur%mod)*(m%mod)%mod))%mod;
            sg=-sg;
            ll b2=q*c-b;
            ll c2=(a-b2*b2)/c;
            b=b2;c=c2;cur=m;
        }
        ans%=mod;
        ans=(ans+mod)%mod;
        cout<<ans<<'\n';
    }
    return 0;
}
