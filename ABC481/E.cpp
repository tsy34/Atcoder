#include<bits/stdc++.h>
using namespace std;
const int N=2e5+5;
struct P{long long x,y;};
P p[N<<1];
long long cross(P&a,P&b){return a.x*b.y-a.y*b.x;}
int half(P&a){return (a.y>0||(a.y==0&&a.x>0))?0:1;}
int main(){
    int T;
    cin>>T;
    while(T--){
        int n;
        cin>>n;
        for(int i=0;i<n;i++) cin>>p[i].x>>p[i].y;
        sort(p,p+n,[](P&a,P&b){
            int ha=half(a),hb=half(b);
            if(ha!=hb)return ha<hb;
            return cross(a,b)>0;
        });
        for(int i=0;i<n;i++) p[i+n]=p[i];
        int ans=0,j=0;
        for(int i=0;i<n;i++){
            if(j<i+1)j=i+1;
            while(j<i+n&&cross(p[i],p[j])>0) j++;
            ans=max(ans,j-i);
        }
        cout<<ans<<'\n';
    }
    return 0;
}
