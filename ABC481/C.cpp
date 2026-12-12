#include<bits/stdc++.h>
using namespace std;
unordered_map<string,int>mp;
int main(){
    int Q;
    cin>>Q;
    string s;
    int nid=1;
    for(int i=0;i<Q;i++){
        cin>>s;
        auto it=mp.find(s);
        if(it!=mp.end()){
            cout<<it->second<<'\n';
        }else{
            mp[s]=nid;
            cout<<nid<<'\n';
            nid++;
        }
    }
    return 0;
}
