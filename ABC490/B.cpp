#include<bits/stdc++.h>
using namespace std;
int a[105],b[105];
int main(){
    int n; cin>>n;
    for(int i=0;i<n;i++) cin>>a[i];
    for(int i=0;i<n;i++) cin>>b[i];
    int ans=0;
    for(int s=0;s<n;s++){
        int cnt=0;
        for(int i=0;i<n;i++){
            if(a[i]==b[(i+s)%n]){
                cnt++;
            }
        }
        ans=max(ans,cnt);
    }
    cout<<ans;
    return 0;
}
