#include<bits/stdc++.h>
using namespace std;
int main(){
    int n,k=0,z=0,b;
    string s;
    cin>>n>>s;
    for(char c:s){
        if(c=='1'){
            k++;
        }
    }
    for(int i=0;i<k;i++){
        if(s[i]=='0'){
            z++;
        }
    }
    b=z;
    for(int i=k;i<n;i++){
        z+=(s[i]=='0')-(s[i-k]=='0');
        b=min(b,z);
    }
    cout<<b;
    return 0;
}
