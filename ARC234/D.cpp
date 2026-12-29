#include<bits/stdc++.h>
using namespace std;
const int mod=998244353;
const int N=505;
inline void add(int &x,int y){x+=y,x-=x>=mod?mod:0;}
inline void dec(int &x,int y){x+=mod-y,x-=x>=mod?mod:0;}
int n,a[N],s[N],pw2[N],f[N][N*N],g[N][N*N];
int main(){
    cin>>n;
    pw2[0]=1;
    for(int i=1;i<N;i++) pw2[i]=2ll*pw2[i-1]%mod;
    for(int i=1;i<=n;i++) cin>>a[i];
    sort(a+1,a+1+n);
    for(int i=1;i<=n;i++) s[i]=a[i]+s[i-1];
    if(s[n]&1){
        cout<<0;
        return 0;
    }
    f[0][0]=g[0][0]=1;
    for(int i=1;i<=n;i++){
        for(int j=0;j<=s[i];j++){
            g[i][j]=(j<=s[i-1]?g[i-1][j]:g[i-1][s[i]-j]);
        }
    }
    for(int i=1;i<=n;i++){
        for(int j=0;j<=s[i];j++){
            if(j<=s[i-1]){
                add(f[i][j],f[i-1][j]);
            }else{
                add(f[i][j],1ll*pw2[i-1]*g[i-1][s[i]-j]);
            }
            if(s[i]-j<=s[i-1]){
                add(f[i][j],f[i-1][s[i]-j]);
            }else{
                add(f[i][j],1ll*pw2[i-1]*g[i-1][j]);
            }
        }
    }
    cout<<f[n][s[n]/2];
    return 0;
}
