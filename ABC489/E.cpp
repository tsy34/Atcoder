#include<bits/stdc++.h>
using namespace std;
struct BIT{
    int n;
    vector<int>t;
    BIT(int n):n(n),t(n+1){}
    void add(int x,int v){
        for(;x<=n;x+=x&-x) t[x]+=v;
    }
    int sum(int x){
        int s=0;
        for(;x;x-=x&-x) s+=t[x];
        return s;
    }
};
int main(){
    int N,M; cin>>N>>M;
    vector<pair<int,int>>p,q;
    for(int i=0,S,L;i<N;i++){
        cin>>S>>L;
        int x=(S+L-1)%M+1,k=M-L;
        p.push_back({x,x+k});
        p.push_back({x+M,x+M+k});
        q.push_back({S,S+L});
    }
    sort(p.begin(),p.end(),[](auto&a,auto&b){return a.first>b.first;});
    sort(q.begin(),q.end(),[](auto&a,auto&b){return a.first>b.first;});
    BIT bit(3*M+5);
    long long ans=0;
    int j=0;
    for(auto [s,r]:q){
        while(j<(int)p.size()&&p[j].first>=s){
            bit.add(p[j++].second,1);
        }
        ans+=bit.sum(r);
    }
    cout<<ans/2;
}
