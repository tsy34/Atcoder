#include<bits/stdc++.h>
using namespace std;
int main(){
    int n,m; cin>>n>>m;
    vector<pair<int,int>>S(n);
    int minSx=INT_MAX,minSy=INT_MAX,maxSx=INT_MIN,maxSy=INT_MIN;
    for(int i=0;i<n;i++){
        int r,c; cin>>r>>c;
        S[i]={r,c};
        if(r<minSx||(r==minSx && c<minSy)){minSx=r;minSy=c;}
        if(r>maxSx||(r==maxSx && c>maxSy)){maxSx=r;maxSy=c;}
    }
    set<pair<int,int>>T;
    int minTx=INT_MAX,minTy=INT_MAX,maxTx=INT_MIN,maxTy=INT_MIN;
    for(int i=0;i<m;i++){
        int r,c; cin>>r>>c;
        T.insert({r,c});
        if(r<minTx||(r==minTx && c<minTy)){minTx=r;minTy=c;}
        if(r>maxTx||(r==maxTx && c>maxTy)){maxTx=r;maxTy=c;}
    }
    int Ar=minTx-minSx,Ac=minTy-minSy;
    int Br=maxTx-maxSx,Bc=maxTy-maxSy;
    auto check=[&](int ar,int ac,int br,int bc)->bool{
        set<pair<int,int>>gen;
        for(auto &p:S){
            int r1=p.first+ar,c1=p.second+ac;
            if(!T.count({r1,c1})) return 0;
            gen.insert({r1,c1});
            int r2=p.first+br, c2=p.second+bc;
            if(!T.count({r2,c2})) return 0;
            gen.insert({r2,c2});
        }
        return (int)gen.size()==m;
    };
    if(Ar==Br&&Ac==Bc){
        if(check(Ar,Ac,Br,Bc)) printf("1\n%d %d\n",Ar,Ac);
        else printf("-1\n");
        return 0;
    }
    if(check(Ar,Ac,Br,Bc)){
        printf("2\n%d %d\n%d %d\n",Ar,Ac,Br,Bc);
        return 0;
    }
    if(n==m&&check(Ar,Ac,Ar,Ac)){
        printf("1\n%d %d\n",Ar,Ac);
        return 0;
    }
    printf("-1");
    return 0;
}
