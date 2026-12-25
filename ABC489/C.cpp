#include<bits/stdc++.h>
using namespace std;
using ll=long long;
struct BIT{
    int n;
    vector<int>t;
    BIT(int n):n(n),t(n+1){}
    void add(int i){
        for(;i<=n;i+=i&-i) t[i]++;
    }
    int sum(int i){
        int s=0;
        for(;i>0;i-=i&-i) s+=t[i];
        return s;
    }
};
int main(){
    int N,Q;
    cin>>N>>Q;
    vector<pair<ll,ll>>p(N);
    for(auto &[l,r]:p) cin>>l>>r;
    vector<tuple<ll,ll,int>>qs(Q);
    for(int i=0;i<Q;i++){
        ll s,e;
        cin>>s>>e;
        qs[i]={e,s,i};
    }
    sort(p.begin(),p.end());
    sort(qs.begin(),qs.end());
    vector<ll>rs;
    for(auto &[l,r]:p) rs.push_back(r);
    sort(rs.begin(),rs.end());
    rs.erase(unique(rs.begin(),rs.end()),rs.end());
    BIT bit(rs.size());
    vector<int>ans(Q);
    int j=0;
    for(auto [e,s,id]:qs){
        while(j<N&&p[j].first<e){
            int pos=lower_bound(rs.begin(),rs.end(),p[j].second)-rs.begin()+1;
            bit.add(pos);
            j++;
        }
        int pos=upper_bound(rs.begin(),rs.end(),s)-rs.begin();
        ans[id]=N-j+bit.sum(pos);
    }
    for(int x:ans) cout<<x<<'\n';
    return 0;
}
