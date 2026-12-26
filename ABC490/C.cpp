#include<bits/stdc++.h>
using namespace std;
const int NEG=-1e9;
int main(){
    int w; cin>>w;
    string s[2];
    cin>>s[0]>>s[1];
    int dp[4]={0,NEG,NEG,NEG};
    for(int j=0;j<w;j++){
        int ndp[4]={NEG,NEG,NEG,NEG};
        for(int cur=0;cur<4;cur++){
            bool ok=1;
            if(cur&1&&s[0][j]=='#') ok=0;
            if(cur&2&&s[1][j]=='#') ok=0;
            if(cur==3) ok=0;
            if(!ok) continue;
            int bits=(cur&1)+(cur>>1&1);
            for(int pre=0;pre<4;pre++){
                if(pre&cur) continue;
                ndp[cur]=max(ndp[cur],dp[pre]+bits);
            }
        }
        for(int m=0;m<4;m++) dp[m]=ndp[m];
    }
    int ans=0;
    for(int m=0;m<4;m++) ans=max(ans,dp[m]);
    cout<<ans;
    return 0;
}
