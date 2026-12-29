#include<bits/stdc++.h>
using namespace std;
using ll=long long;
const int mod=998244353;
const int N=3e5+5;
int n,p[N],bit[N];
ll pw2[N];
void add(int i,int v){
    while(i<=n){
        bit[i]+=v;
        i+=i&-i;
    }
}
int query(int i){
    int s=0;
    while(i>0){
        s+=bit[i];
        i-=i&-i;
    }
    return s;
}
int main(){
    cin>>n;
    for(int i=1;i<=n;i++){
        cin>>p[i];
        add(p[i],1);
    }
    pw2[0]=1;
    for(int i=1;i<=n;i++) pw2[i]=pw2[i-1]*2%mod;
    int l=1,r=n,rev=0;
    ll ans=0;
    while(l<r){
        int m=r-l+1;
        int mx1,mx2;
        if(p[l]>p[r]){
            mx1=l;mx2=p[l];
        }else{
            mx1=r;mx2=p[r];
        }
        int first=rev?r:l;
        if(mx1==first){
            ans++;
            if(ans>=mod)ans-=mod;
            rev^=1;
        }
        int rk=query(mx2);
        if(rk<m){
            ans+=pw2[m-rk-1];
            ans%=mod;
        }
        add(mx2,-1);
        if(mx1==l) l++;
        else r--;
    }
    cout<<ans%mod;
    return 0;
}
