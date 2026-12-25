#include<bits/stdc++.h>
using namespace std;
const int MOD=998244353;

struct LCT{
    int n;
    vector<array<int,2>>ch;
    vector<int>fa,val,sum,mul,ans,stk;
    vector<unsigned char>act;

    LCT(int n):n(n),ch(n+1),fa(n+1),val(n+1),sum(n+1),mul(n+1,1),ans(n+1),act(n+1){
        stk.reserve(n+1);
    }

    bool isRoot(int x){
        int f=fa[x];
        return !f||(ch[f][0]!=x&&ch[f][1]!=x);
    }

    void apply(int x,int m){
        if(!x)return;
        val[x]=(long long)val[x]*m%MOD;
        sum[x]=(long long)sum[x]*m%MOD;
        mul[x]=(long long)mul[x]*m%MOD;
    }

    void push(int x){
        if(mul[x]!=1){
            apply(ch[x][0],mul[x]);
            apply(ch[x][1],mul[x]);
            mul[x]=1;
        }
    }

    void pull(int x){
        sum[x]=((long long)sum[ch[x][0]]+val[x]+sum[ch[x][1]])%MOD;
    }

    void rot(int x){
        int y=fa[x],z=fa[y],k=(ch[y][1]==x),w=ch[x][k^1];
        if(!isRoot(y))ch[z][ch[z][1]==y]=x;
        fa[x]=z;
        ch[x][k^1]=y;
        fa[y]=x;
        ch[y][k]=w;
        if(w)fa[w]=y;
        pull(y);
        pull(x);
    }

    void splay(int x){
        stk.clear();
        int y=x;
        stk.push_back(y);
        while(!isRoot(y)){
            y=fa[y];
            stk.push_back(y);
        }
        for(int i=(int)stk.size()-1;i>=0;i--)push(stk[i]);

        while(!isRoot(x)){
            int y=fa[x],z=fa[y];
            if(!isRoot(y)){
                if((ch[y][0]==x)^(ch[z][0]==y))rot(x);
                else rot(y);
            }
            rot(x);
        }
    }

    void access(int x){
        int last=0;
        for(int u=x;u;){
            splay(u);

            int seg=((long long)sum[ch[u][0]]+val[u])%MOD;
            if(act[u])ans[u]=(ans[u]+seg)%MOD;

            apply(ch[u][0],2);
            val[u]=(long long)val[u]*2%MOD;
            act[u]=1;

            ch[u][1]=last;
            pull(u);

            last=u;
            u=fa[u];
        }
    }
};

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin>>N;

    vector<int>p(N+1),v(N+1);
    for(int i=2;i<=N;i++)cin>>p[i];
    for(int i=1;i<=N;i++)cin>>v[i];

    LCT t(N);

    for(int i=2;i<=N;i++)t.fa[i]=p[i];
    for(int i=1;i<=N;i++){
        t.val[i]=v[i];
        t.sum[i]=v[i];
    }

    for(int i=1;i<=N;i++)t.access(i);

    for(int i=1;i<=N;i++)cout<<t.ans[i]<<'\n';
}
