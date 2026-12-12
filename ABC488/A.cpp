#include<bits/stdc++.h>
using namespace std;
int main(){
    string s,t,u;
    cin>>s>>t>>u;
    bool ok=(u[0]==s[0]||u[0]==s[1])&&(u[1]==t[0]||u[1]==t[1]);
    cout<<(ok?"Yes":"No");
    return 0;
}
