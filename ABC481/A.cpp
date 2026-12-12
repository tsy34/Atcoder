#include<bits/stdc++.h>
using namespace std;
int main(){
    int a,b;
    cin>>a>>b;
    int s=a+b,d=0;
    while(s>0){d++;s/=10;}
    cout<<d;
    return 0;
}
