#include<bits/stdc++.h>
using namespace std;
using ll=long long;
using i128=__int128_t;
ll len[105],delta[105];
int main(){
    string S;
    int K;ll W;
    cin>>S>>K>>W;
    int n=S.size();
    ll INF=W+1;
    vector<array<ll,6>>cnt(K+1);
    for(auto &x:cnt)x.fill(0);
    len[0]=1;
    cnt[0][0]=1;
    int fc=0;
    for(char ch:S)fc+=ch=='F';
    for(int i=1;i<=K;i++){
        i128 v=(i128)(n-fc)+(i128)fc*len[i-1];
        len[i]=v>INF?INF:(ll)v;
        array<ll,6>cc{};
        int cur=0;
        for(char ch:S){
            if(ch=='L'){
                cur=(cur+1)%6;
            }else if(ch=='R'){
                cur=(cur+5)%6;
            }else{
                if(len[i]<=W){
                    for(int d=0;d<6;d++){
                        cc[(d+cur)%6]+=cnt[i-1][d];
                    }
                }
                cur=(cur+delta[i-1])%6;
            }
        }
        delta[i]=cur;
        if(len[i]<=W)cnt[i]=cc;
    }
    array<ll,6>c{};
    int dir=0;
    function<void(int,ll)>consume=[&](int lv,ll take){
        if(!take) return;
        if(!lv){
            c[dir]+=take;
            return;
        }
        for(char ch:S){
            if(!take) break;
            if(ch=='F'){
                ll bl=len[lv-1];
                if(bl<=take){
                    for(int d=0;d<6;d++){
                        c[(d+dir)%6]+=cnt[lv-1][d];
                    }
                    dir=(dir+delta[lv-1])%6;
                    take-=bl;
                }else{
                    consume(lv-1,take);
                    take=0;
                }
            }else{
                dir=(dir+(ch=='L'?1:5))%6;
                take--;
            }
        }
    };
    consume(K,W);
    ll a[3]={c[0],c[4],c[2]};
    ll b[3]={c[3],c[1],c[5]};
    ll A=min({a[0],a[1],a[2]});
    ll B=min({b[0],b[1],b[2]});
    vector<ll>t(3);
    for(int i=0;i<3;i++) t[i]=a[i]-b[i];
    sort(t.begin(),t.end());
    ll d=max(-B,min(A,t[1]));
    i128 kept=3*(i128)d;
    for(int i=0;i<3;i++) kept+=2*(i128)min(a[i]-d,b[i]);
    ll tot=0;
    for(ll x:c) tot+=x;
    cout<<tot-(ll)kept;
    return 0;
}
