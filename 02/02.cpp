#include <iostream>
#include <fstream>
#include <string>
#include <unordered_map>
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

//To same color always six
int main(){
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

    std::cout << distance << std::endl;
}