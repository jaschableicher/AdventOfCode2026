#include <iostream>
#include <unordered_map>
#include <queue>
#include <fstream>
using namespace std;
//Read in the 01.txt file as a vector

unordered_map<int,int> readInIdsFreq(){
    unordered_map<int,int> freqs;
    //Read in file
    std::ifstream id_file("01.txt");
    if(!id_file.is_open()){
        std::cerr<<"Error opening file" << std::endl;
        return {};
    }
    int value;
    while(id_file >> value){
        freqs[value]++;
    }
    return freqs;
}

int main(){
    unordered_map<int,int> ids= readInIdsFreq();
    if(ids.empty()) return -1;
    //using a min heap for three biggest
    priority_queue<pair<int,int>,std::vector<pair<int,int>>, std::greater<pair<int,int>>> q;
    //max heap for three smallest:
    //priority_queue<pair<int,int>> q;



    for(const auto id : ids){
        q.push({id.second,id.first});// freq, id -->sorted therefore via freq
        while(q.size()>3) q.pop();
    }

    long result =1;
    while(!q.empty()){
        std::cout << q.top().second << std::endl;
        result*=q.top().second;
        q.pop();
    }
    std::cout << result << std::endl;
}