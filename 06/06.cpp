#include <iostream>
#include <fstream>
#include <sstream>

#include <string>
#include <unordered_map>
#include <algorithm>
#include <vector>
#include <unordered_set>
#include <queue>
#include <cstdint>
#include <utility>
using namespace std;
//Read in the 01.txt file as a vector

unordered_map<int,unordered_set<int>> readInData(int& largest){

    //Read in file
    std::ifstream id_file("06.txt");
    if(!id_file.is_open()){
        std::cerr<<"Error opening file" << std::endl;
        return {};
    }
    string value;
    unordered_map<int,unordered_set<int>> data;
    while(id_file >> value){
        for (char& c : value) {
            if (c == '-' || c == ',')
                c = ' ';
        }

        stringstream ss(value);
        int u, v;

        if (!(ss >> u))
            continue;

        data[u];

        while (ss >> v) {
            data[u].insert(v);
            data[v].insert(u);
        }
    }
    return data;
}


void part1(){
    vector<vector<int>> adjList;
    int largest = 0;
    auto data = readInData(largest);
    

    queue<int> q;
    unordered_set<int> visited;
   
    for(const auto& [node, neighbors]:data){
        if(neighbors.size()<4){
            q.push(node);
            visited.insert(node);
        }
    }
    int center=-1;
    while(!q.empty()){
        int current = q.front();
        q.pop();
        center=current;

        for(int neighbor : data.at(current)){
            if(visited.insert(neighbor).second){
                q.push(neighbor);
            }
        }
    }
    cout << center << endl;
}

//First test answer must be six!
int main(){
    part1();
}