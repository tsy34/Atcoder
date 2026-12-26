#include<bits/stdc++.h>
using namespace std;
int main(){
    string s[5];
    for(auto&x:s)cin>>x;
    int ans=5;
    for(int i=0;i<5;i++){
        int r=0,c=0;
        for(int j=0;j<5;j++){
            r+=(s[i][j]=='.');
            c+=(s[j][i]=='.');
        }
        ans=min(ans,min(r,c));
    }
    int a=0,b=0;
    for(int i=0;i<5;i++){
        a+=(s[i][i]=='.');
        b+=(s[i][4-i]=='.');
    }
    cout<<min(ans,min(a,b));
    return 0;
}
