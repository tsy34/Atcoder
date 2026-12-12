#include<bits/stdc++.h>
using namespace std;
const int M=998244353,G=3,N=120005,L=2*N+5;
int f[N+5],invf[N+5],p2[N+5];
int rt[22],irt[22],ilp[22];
int qp(int a,long long e){
    long long r=1,x=a;
    while(e){if(e&1)r=r*x%M;x=x*x%M;e>>=1;}
    return r;
}
void NTT(vector<int>&a,bool inv){
    int n=a.size();
    for(int i=1,j=0;i<n;i++){
        int b=n>>1;
        while(j&b){j^=b;b>>=1;}
        j^=b;
        if(i<j)swap(a[i],a[j]);
    }
    int lv=0;
    for(int len=2;len<=n;len<<=1){
        lv++;
        int wl=inv?irt[lv]:rt[lv];
        for(int i=0;i<n;i+=len){
            long long w=1;
            int h=len>>1;
            for(int j=0;j<h;j++){
                int u=a[i+j],v=(int)(w*a[i+j+h]%M);
                int x=u+v;if(x>=M)x-=M;
                int y=u-v;if(y<0)y+=M;
                a[i+j]=x;a[i+j+h]=y;
                w=w*wl%M;
            }
        }
    }
    if(inv){
        int lg=__builtin_ctz(n),iN=ilp[lg];
        for(int&x:a)x=(int)(1ll*x*iN%M);
    }
}
vector<int> mul(const vector<int>&A,const vector<int>&B){
    if(A.empty()||B.empty())return{};
    if(min(A.size(),B.size())<=32||1LL*A.size()*B.size()<=200000){
        vector<int>C(A.size()+B.size()-1,0);
        for(int i=0;i<(int)A.size();i++){
            if(!A[i])continue;
            for(int j=0;j<(int)B.size();j++)
                C[i+j]=(C[i+j]+1ll*A[i]*B[j])%M;
        }
        return C;
    }
    int need=A.size()+B.size()-1,n=1;
    while(n<need)n<<=1;
    vector<int>FA(A.begin(),A.end()),FB(B.begin(),B.end());
    FA.resize(n);FB.resize(n);
    NTT(FA,0);NTT(FB,0);
    for(int i=0;i<n;i++)FA[i]=(int)(1ll*FA[i]*FB[i]%M);
    NTT(FA,1);
    FA.resize(need);
    return FA;
}
int Cb(int n,int k){
    if(k<0||k>n)return 0;
    return (int)(1ll*f[n]*invf[k]%M*invf[n-k]%M);
}
vector<int> mb(vector<int>A,int k){
    if(!k)return A;
    if(A.empty())return{};
    vector<int>B(k+1);
    for(int j=0;j<=k;j++)B[j]=Cb(k,j);
    vector<int>C=mul(A,B);
    if((int)C.size()>N+2)C.resize(N+2);
    return C;
}
struct E{int v,t;};
E e[2*N];
int c1[L],d1[L],w1[L];
int ic=0,fv=0;
int n=0;
struct T{int a,b;vector<int> q;};
T bd(int l,int r){
    if(r-l==1){
        T res;res.a=c1[l];res.b=d1[l];
        res.q.assign(2,0);res.q[1]=w1[l];
        return res;
    }
    int m=(l+r)>>1;
    T L=bd(l,m),R=bd(m,r);
    int a=L.a,b=min(L.b,R.b);
    int sl=L.b-b,sr=R.b-b,cr=R.a-a;
    if(sl>0)L.q=mb(move(L.q),sl);
    if(cr>0){
        vector<int>t(cr,0);
        t.insert(t.end(),R.q.begin(),R.q.end());
        R.q.swap(t);
    }
    if(sr>0)R.q=mb(move(R.q),sr);
    if(L.q.size()<R.q.size())L.q.resize(R.q.size(),0);
    for(int i=0;i<(int)R.q.size();i++){
        L.q[i]+=R.q[i];
        if(L.q[i]>=M)L.q[i]-=M;
    }
    if((int)L.q.size()>N+2)L.q.resize(N+2);
    T res;res.a=a;res.b=b;res.q=move(L.q);
    return res;
}
int main(){
    cin>>n;
    for(int i=0;i<n;i++){
        int a,b;cin>>a>>b;
        e[2*i]={a,0};e[2*i+1]={b,1};
    }
    int te=2*n;
    sort(e,e+te,[](const E&x,const E&y){return x.v<y.v;});
    f[0]=1;
    for(int i=1;i<=n+2;i++)f[i]=(int)(1LL*f[i-1]*i%M);
    invf[n+2]=qp(f[n+2],M-2);
    for(int i=n+1;i>=0;i--)invf[i]=(int)(1LL*invf[i+1]*(i+1)%M);
    p2[0]=1;
    for(int i=1;i<=n;i++)p2[i]=(int)(2LL*p2[i-1]%M);
    for(int lg=1;lg<=20;lg++){
        int len=1<<lg;
        rt[lg]=qp(G,(M-1)/len);
        irt[lg]=qp(rt[lg],M-2);
        ilp[lg]=qp(len,M-2);
    }
    int c=0,d=0,idx=0;
    fv=e[0].v;
    while(idx<te){
        int val=e[idx].v,j=idx,aD=0,sD=0,aC=0;
        while(j<te&&e[j].v==val){
            if(!e[j].t)aD++;else{sD++;aC++;}
            j++;
        }
        d+=aD-sD;c+=aC;
        int nv=(j<te?e[j].v:val);
        if(nv>val){
            long long len=nv-val;
            int w=(int)(len%M);
            w1[ic]=(int)(1LL*w*p2[n-d]%M);
            c1[ic]=c;d1[ic]=d;
            ic++;
        }
        idx=j;
    }
    T root=bd(0,ic);
    vector<int>P;
    P.assign(root.a,0);
    P.insert(P.end(),root.q.begin(),root.q.end());
    P=mb(move(P),root.b);
    if((int)P.size()<n+1)P.resize(n+1,0);
    long long bs=1LL*fv%M*p2[n]%M;
    long long cur=bs;
    for(int k=1;k<=n;k++){
        cur+=P[k];cur%=M;
        cout<<cur<<'\n';
    }
    return 0;
}
