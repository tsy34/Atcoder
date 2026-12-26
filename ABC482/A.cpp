#include<bits/stdc++.h>
using namespace std;
int main(){
    string s;
    cin>>s;
    int c=count(s.begin(),s.end(),'o');
    cout<<(c%2?"odd":"even")<<'\n';
}
