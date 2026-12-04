#include <iostream>
#include <fstream>
#include <string>
#include <unordered_map>
#include <algorithm>
#include <vector>
#include <unordered_set>
#include <cstdint>
using namespace std;
//Read in the 01.txt file as a vector

vector<string> readInData(){

    //Read in file
    std::ifstream id_file("04.txt");
    if(!id_file.is_open()){
        std::cerr<<"Error opening file" << std::endl;
        return {};
    }
    string value;
    vector<string> data;
    while(id_file >> value){
        data.push_back(value);
    }
    return data;
}
int part1(){
    auto data = readInData();
    int cost = 0;
    for(const string& barcode : data){
        std::cout << barcode << "\n";
        //Check for repeating sequence!
        int n = static_cast<int>(barcode.size());
        if (n == 0) {
            return 0;
        }
        //Jede pattern länge checken
        for (int len = 1; len <= n; ++len) {
            std::vector<char> pattern(len, '?');
            bool valid = true;
            //Denn string mit dem aktuellen pattern checken
            for(int i = 0; i<n; i++){
                char c = barcode[i];
                if(c=='?') continue;
                char& slot = pattern[i%len];
                if(slot =='?'){
                    slot=c;
                }else if(slot!=c){
                    valid=false;
                    break;
                }
            }
            if(valid) {
                cost+=len;
                break;
            }
        }
        
    }
    return cost;
}
int part2(){
 auto data = readInData();
    int cost = 0;
    string barcode;
    for(const string& code : data){
        barcode.append(code);
    }
    //Check for repeating sequence!
    int n = static_cast<int>(barcode.size());
    if (n == 0) {
        return 0;
    }
    //Jede pattern länge checken
    for (int len = 1; len <= n; ++len) {
        std::vector<char> pattern(len, '?');
        bool valid = true;
        //Denn string mit dem aktuellen pattern checken
        for(int i = 0; i<n; i++){
            char c = barcode[i];
            if(c=='?') continue;
            char& slot = pattern[i%len];
            if(slot =='?'){
                slot=c;
            }else if(slot!=c){
                valid=false;
                break;
            }
        }
        if(valid) {
            cost+=len;
            break;
        }
    }
    return cost;
}
//To same color always six
int main(){
    //std::cout << part1() << std::endl;
    std::cout << part2() << std::endl;
}