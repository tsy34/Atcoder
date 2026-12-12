#include<bits/stdc++.h>
using namespace std;
using ll=long long;
using lll=__int128;
int main(){
    ll a,b; cin>>a>>b;
    lll A=a,B=b;
    if(B>=2*A){
        puts("-1");
        return 0;
    }
    lll D=2*A-B;
    int k=0;
    lll v=D;
    while(v<A){
        v*=2;
        k++;
    }
    cout<<k+1;
    return 0;
}
