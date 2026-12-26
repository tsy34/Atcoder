#include<bits/stdc++.h>
using namespace std;
using ll=long long;
struct BD{int med;ll cost;};
struct BL{int l,r,med;ll cost;};
ll pref[8][200005];
int main(){
    int n; cin>>n;
    vector<pair<int,int>> pts(n);
    for(auto&p:pts) cin>>p.first>>p.second;
    sort(pts.begin(),pts.end());
    vector<int>xs[8],z[8];
    int len[8]={};
    for(auto&p:pts) xs[p.second-1].push_back(p.first);
    for(int c=0;c<8;c++){
        len[c]=xs[c].size();
        z[c].resize(len[c]);
        pref[c][0]=0;
        for(int j=0;j<len[c];j++){
            z[c][j]=xs[c][j]-j;
            pref[c][j+1]=pref[c][j]+z[c][j];
        }
    }
    vector<int>col;
    for(int c=0;c<8;c++) if(len[c]) col.push_back(c);
    int T=col.size();
    unordered_map<unsigned,BD>mp;
    mp.reserve(200000);
    auto get=[&](const vector<int>& seq,int l,int r)->BD{
        unsigned key=1;
        for(int t=l;t<=r;t++)key=(key<<3)|seq[t];
        auto it=mp.find(key);
        if(it!=mp.end()) return it->second;
        ll tot=0,lo=LLONG_MAX,hi=LLONG_MIN;
        int cum=0;
        for(int t=l;t<=r;t++){
            int c=seq[t];
            tot+=len[c];
            lo=min(lo,(ll)z[c][0]-cum);
            hi=max(hi,(ll)z[c][len[c]-1]-cum);
            cum+=len[c];
        }
        ll need=(tot+1)/2;
        ll L=lo,R=hi;
        while(L<R){
            ll mid=(L+R)>>1;
            ll cnt=0;cum=0;
            for(int t=l;t<=r;t++){
                int c=seq[t];
                cnt+=upper_bound(z[c].begin(),z[c].end(),(int)(mid+cum))-z[c].begin();
                cum+=len[c];
            }
            if(cnt>=need)R=mid;
            else L=mid+1;
        }
        ll med=L,cost=0;cum=0;
        for(int t=l;t<=r;t++){
            int c=seq[t];
            ll thr=med+cum;
            int p=upper_bound(z[c].begin(),z[c].end(),(int)thr)-z[c].begin();
            cost+=(thr*p-pref[c][p])+(pref[c][len[c]]-pref[c][p])-thr*(len[c]-p);
            cum+=len[c];
        }
        BD bd{(int)med,cost};
        mp.emplace(key,bd);
        return bd;
    };
    ll ans=LLONG_MAX;
    vector<int>seq=col;
    sort(seq.begin(),seq.end());
    do{
        int pre[8]={};
        for(int t=1;t<T;t++){
            pre[t]=pre[t-1]+len[seq[t-1]];
        }
        vector<BL>st;
        st.reserve(T);
        for(int t=0;t<T;t++){
            BD bd=get(seq,t,t);
            st.push_back({t,t,bd.med-pre[t],bd.cost});
            while(st.size()>=2&&st[st.size()-2].med>st[st.size()-1].med){
                BL b=st.back();st.pop_back();
                int l=st.back().l;st.pop_back();
                BD nb=get(seq,l,b.r);
                st.push_back({l,b.r,nb.med-pre[l],nb.cost});
            }
        }
        ll cur=0;
        for(auto&b:st)cur+=b.cost;
        ans=min(ans,cur);
    }while(next_permutation(seq.begin(),seq.end()));
    cout<<ans;
    return 0;
}
