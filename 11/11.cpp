#include <vector>
#include <string>
#include <fstream>
#include <iostream>
#include <set>
#include <queue>
#include <unordered_map>
#include <array>
#include <utility>
#include <sstream>
using namespace std;
vector<string> readInData(){

    //Read in file
    std::ifstream id_file("11.txt");
    if(!id_file.is_open()){
        std::cerr<<"Error opening file" << std::endl;
        return {};
    }
    string value;
    vector<string> data;

    while(getline(id_file, value)){
        value.erase(0, 6);
        data.push_back(value);

    }
    return data;
}
void calcAcc(string& instruction, long long& acc){
    //find if if is present, if sp split the instruction, if not find + or minus and calculate approprietly
    
    size_t if_idx = instruction.find("if");
    if(if_idx != string::npos){
        //THere is a condition
        //return if the condition is invalid, otherwise return the first half of the string, the next part does the rest!

        string condition = instruction.substr(instruction.find(" ",if_idx));//The rest
        
        stringstream parts(condition);
        string first, op, second;
        parts >> first >> op >> second;
        cout << condition << endl;
        //First is always acc
        long long second_num = stoll(second);
        if(op=="<"){
            if(acc>=second_num) return;
        }else{
            if(acc<=second_num) return;
        }
        instruction=instruction.substr(0,if_idx);
    }
    // Split into the first string, operator string, and third string.
    istringstream parts(instruction);
    string first, op, second;
    parts >> first >> op >> second;

    long long first_num = first == "acc"?acc:stoll(first);
    long long second_num = second == "acc"?acc:stoll(second);

    if(op=="+"){
        acc=first_num+second_num;
    }else{
        acc=first_num-second_num;
    }
        
    
}

int itemNumber = 2026;
void part1(){
    auto data=readInData();
    long long acc=itemNumber;
    for(auto& instruction : data){
        calcAcc(instruction, acc);
    }
    cout << acc << endl;
}

int main(){
    part1();
}