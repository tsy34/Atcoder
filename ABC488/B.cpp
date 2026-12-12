#include<bits/stdc++.h>
using namespace std;
bool v[30];
int main(){
    string s;
    cin>>s;
    for(char c:s){
        if(!v[c-'a']){
            v[c-'a']=1;
            cout<<c;
        }
    }
    return 0;
}
