//
// Created by 29368 on 25-9-6.

#include<iostream>

using namespace std;


int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int n;
    cin>>n;
    int num=0;
    while(n--) {
        int m;
        cin>>m;
        num += m;
        cout<< num << '\n';
    }

    return 0;
}
