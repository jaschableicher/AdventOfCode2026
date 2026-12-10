#include <vector>
#include <string>
#include <fstream>
#include <iostream>
#include <set>
#include <queue>

#include <utility>
using namespace std;

vector<vector<string>> readInData(){

    //Read in file
    std::ifstream id_file("10.txt");
    if(!id_file.is_open()){
        std::cerr<<"Error opening file" << std::endl;
        return {};
    }
    string value;
    vector<vector<string>> data;
    int index=0;
    data.push_back({});
    while(getline(id_file, value)){
        if(value.empty()){
            data.push_back({});
            ++index;
            continue;
        }
        data[index].push_back(value);

    }
    return data;
}

vector<pair<int,int>> dirs = {{0,1},{0,-1},{1,0},{-1,0}};
int dfs(vector<string>& grid,set<pair<int,int>>& visited,queue<pair<int,int>> path, int row, int col){
    if(row>=grid.size()||col>=grid[0].size()) return 0;
    if(grid[row][col]=='#' || visited.contains({row,col})) return 0;
    visited.insert({row,col});
    path.emplace(row, col);
    if(grid[row][col]=='S') return path.size()-1;

    for(auto& dir : dirs){
        int res = dfs(grid, visited,path,row+dir.first,col+dir.second);
        if(res!=0) {

            return res;
        }
    }
    path.pop();

    return 0;
}

int calcSteps(vector<string>& grid){
    //Now first search for the @ signs, then using BFS or DFS (->check) search for the S
    //Can skip furst always
    long long totalSteps=0;
    for(int row = 1;row<grid.size()-1;++row){
        for(int col = 1;col<grid[0].size()-1;++col){
            if(grid[row][col]=='@'){
                set<pair<int,int>> visited;
                queue<pair<int,int>> path;
                int steps=dfs(grid,visited,path,row,col);
                totalSteps+=steps;
            }
        }
    }
    cout << "Result: " <<totalSteps << endl;

    return totalSteps;

}

void part1(){
    auto data = readInData();
    cout << data.size() << endl;
    long long steps = 1;

    for(auto& grid : data){
        steps*=calcSteps(grid);
    }

    cout << steps << endl;

}
int main(){
    part1();
    return 0;
}
