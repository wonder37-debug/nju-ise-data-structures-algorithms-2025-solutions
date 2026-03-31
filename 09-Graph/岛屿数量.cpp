/*
 * 岛屿数量：在 5×5 的网格中统计岛屿数量并找出最大岛屿面积，使用 DFS 洪水填充算法
 */
#include <bits/stdc++.h>
using namespace std;

// void dfs(vector<vector<int>>&map ,int i,int j) {
//     if(i<0||i>map.size()||j<0||j>map[0].size()||map[i][j]==0) {
//         return ;
//     }
//     map[i][j]=0;
//     dfs(map,i-1,j);
//     dfs(map,i+1,j);
//     dfs(map,i,j-1);
//     dfs(map,i,j+1);
// }

int dfs(vector<vector<int>>&map ,int i,int j) {
    if(i<0||i>=map.size()||j<0||j>=map[0].size()||map[i][j]==0) {
        return 0;
    }
    map[i][j]=0;
    return 1+dfs(map,i-1,j)+dfs(map,i+1,j)+dfs(map,i,j-1)+dfs(map,i,j+1);
}

int main() {
    vector map(5,vector<int>(5));
    for(int i=0;i<5;i++) {
        for(int j=0;j<5;j++) {
            cin>>map[i][j];
        }
    }
    int count=0;
    int max_area=0;
    for(int i=0;i<5;i++) {
        for(int j=0;j<5;j++) {
            if(map[i][j]==1) {
                count++;
                max_area=max(max_area,dfs(map,i,j));
            }
        }
    }
    cout<<"岛屿个数"<<count<<" "<<"最大面积"<<max_area<<endl;
}