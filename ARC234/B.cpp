#include<bits/stdc++.h>
using namespace std;
const int N=2e5+5;
int fa[N],n,m,q,a,b;
int id[N],tid;
int num1[5];
vector<int>e[N];
bool can[4];
string col;
int find(int x){
    return fa[x]==x?x:fa[x]=find(fa[x]);
}
int main(){
    ios::sync_with_stdio(0); cin.tie(0);
    cin>>n>>m>>q>>col;
    col=" "+col;
    for(int i=1;i<=m;i++){
        cin>>a>>b;
        e[a].push_back(b);
        e[b].push_back(a);
    }
    for(int i=1;i<=n;i++) fa[i]=i;
    for(int i=1;i<=n;i++){
        if((int)e[i].size()>=3){
            for(int j=1;j<(int)e[i].size();j++){
                fa[find(e[i][j])]=find(e[i][0]);
            }
        }
        if((int)e[i].size()<=1) continue;
        for(int j=0;j<(int)e[i].size();j++){
            int v=e[i][j];
            int p=(!j?e[i][1]:e[i][0]);
            for(int k=0;k<(int)e[v].size();k++){
                if(e[v][k]!=i){
                    fa[find(p)]=find(e[v][k]);
                    break;
                }
            }
        }
    }
    for(int i=1;i<=n;i++){
        if(find(i)==i){
            for(int j=1;j<=n;j++)
                if(find(j)==i) id[j]=tid;
            tid++;
        }
    }
    for(int i=1;i<=n;i++){
        if(col[i]=='1'){
            num1[id[i]]++;
        }
    }
    for(int i=1;i<=n;i++){
        int num[3]={0,0,0};
        for(int v:e[i]) num[id[v]]++;
        for(int j=0;j<3;j++){
            if(!num[j]) continue;
            num[j]--;
            for(int k=0;k<3;k++){
                if(num[k]){
                    if(id[i]==j) can[k]=1;
                    else if(id[i]==k) can[j]=1;
                    else if(j==k) can[id[i]]=1;
                    else can[3]=1;
                }
            }
            num[j]++;
        }
    }
    while(q--){
        cin>>a;
        if(col[a]=='1') num1[id[a]]--,col[a]='0';
        else num1[id[a]]++,col[a]='1';
        bool p=0;
        for(int i=0;i<16;i++){
            int h[3];
            for(int j=0;j<3;j++) h[j]=num1[j];
            for(int j=0;j<4;j++){
                if(((i>>j)&1)&&can[j]){
                    if(j<=2) h[j]++;
                    else h[0]++,h[1]++,h[2]++;
                }
            }
            if(h[0]%2==0&&h[1]%2==0&&h[2]%2==0) p=1;
        }
        cout<<(p?"Yes\n":"No\n");
    }
    return 0;
}
