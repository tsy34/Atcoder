#include<bits/stdc++.h>
using namespace std;
using ll=long long;
const int N=2e5+5;
const ll INF=1ll<<60;
int n,k;
int d[N],dl[N],bv[N],al[N],freq[8];
ll dp[8],ndp[8];
int main(){
    cin>>n>>k;
    for(int i=0;i<n;i++) cin>>d[i];
    for(int i=0;i<n;i++){
        int b; cin>>b;
        d[i]=(b-d[i]+8)%8;
    }
    for(int i=0;i<n;i++){
        dl[i]=(d[i]-d[(i-1+n)%n]+8)%8;
    }
    int g=__gcd(n,k),l=n/g;
    for(int r=0;r<g;r++){
        int cur=r,val=0;
        for(int s=0;s<l;s++){
            bv[cur]=val;
            int nx=(cur+k)%n;
            val=(val+dl[nx])%8;
            cur=nx;
        }
        if(val){
            puts("-1");
            return 0;
        }
    }
    for(int i=0;i<g;i++) al[i]=0;
    int bs=0;
    for(int t=0;t<k;t++){
        int idx=t?n-t:0;
        al[idx%g]++;
        bs+=bv[idx];
    }
    bs%=8;
    for(int x=0;x<8;x++) dp[x]=INF;
    dp[0]=0;
    for(int r=0;r<g;r++){
        for(int x=0;x<8;x++) freq[x]=0;
        int cur=r;
        for(int s=0;s<l;s++){
            freq[bv[cur]]++;
            cur=(cur+k)%n;
        }
        ll cost[8];
        for(int c=0;c<8;c++){
            ll s=0;
            for(int v=0;v<8;v++) s+=1ll*freq[v]*((v+c)&7);
            cost[c]=s;
        }
        for(int x=0;x<8;x++) ndp[x]=INF;
        int a=al[r]&7;
        for(int rem=0;rem<8;rem++){
            if(dp[rem]>=INF) continue;
            for(int c=0;c<8;c++){
                int nr=(rem+a*c)&7;
                ll val=dp[rem]+cost[c];
                if(val<ndp[nr]) ndp[nr]=val;
            }
        }
        for(int x=0;x<8;x++) dp[x]=ndp[x];
    }
    int tg=(d[0]-bs+8)%8;
    cout<<(dp[tg]>=INF/2?-1:dp[tg]);
    return 0;
}
