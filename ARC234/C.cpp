#include<bits/stdc++.h>
using namespace std;
int main(){
    cout<<"2013\n"
        <<"- 3 1 2\n- 3 3 2\n- 3 1 3\n^ 3 3\n- 2 1 2\n^ 2 2\n"
        <<"^ 4 1\n- 2 4 2\n^ 1 1\n";
    for(int i=0;i<1000;i++) cout<<"- 4 4 2\n- 2 2 3\n";
    cout<<"- 1 1 4\n^ 1 1\n^ 4 4\n- 1 1 4\n";
    return 0;
}
