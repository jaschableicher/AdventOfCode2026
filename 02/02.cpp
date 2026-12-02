#include <iostream>
#include <fstream>
#include <string>
#include <unordered_map>
#include <algorithm>
#include <array>
using namespace std;
//Read in the 01.txt file as a vector

string readInWaypoints(){

    //Read in file
    std::ifstream id_file("02.txt");
    if(!id_file.is_open()){
        std::cerr<<"Error opening file" << std::endl;
        return {};
    }
    char value;
    string waypoints;
    while(id_file >> value){
        waypoints.push_back(value);
    }
    return waypoints;
}
int part1(){
    string waypoints = readInWaypoints();
    //Start is at red
    int distance = 0;
    char prev = 'r';
    const unordered_map<char,int> indexes={
        {'r',0},
        {'o',1},
        {'y',2},
        {'g',3},
        {'b',4},
        {'v',5},//o->r = 1 
    };
    for(const char c : waypoints){
        //Get distance prev to c
        if(prev==c){
            distance+=6;
        }else{
            int index_current = indexes.at(c);
            int index_prev = indexes.at(prev);
            if(index_prev>index_current){
                distance+=(6-index_prev)+index_current;
            }else{
                distance+=index_current-index_prev;
            }
        }
        prev=c;
    }
    return distance;
}
int part2(){
    string waypoints = readInWaypoints();

    //sort the waypoints in custom order : roygbv --> As start is at r

    std::string_view order = "rvbgyo";
    
    ranges::sort(waypoints, [&](char a, char b){
        return order.find(a)<order.find(b);
    });

    std::cout << waypoints << std::endl;
    char prev = 'r';
    const unordered_map<char,int> indexes={
        {'r',0},
        {'o',1},
        {'y',2},
        {'g',3},
        {'b',4},
        {'v',5},//o->r = 1 
    };
    int distance=0;
    for(const char c : waypoints){
        //Get distance prev to c
        if(prev==c){
            distance+=6;
        }else{
            int index_current = indexes.at(c);
            int index_prev = indexes.at(prev);
            if(index_prev>index_current){
                distance+=(6-index_prev)+index_current;
            }else{
                distance+=index_current-index_prev;
            }
        }
        prev=c;
    }
    return distance;
}
//To same color always six
int main(){
    //std::cout << part1() << std::endl;
    std::cout << part2() << std::endl;
}