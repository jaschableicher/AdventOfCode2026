#include <algorithm>
#include <stdexcept>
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
#include <limits>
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



vector<pair<long long, long long>> reverseInstruction(const string& instruction,
                                 const vector<pair<long long, long long>>& currentRanges) {
    
    istringstream parts(instruction);
    string first, op, second;
    parts >> first >> op >> second;

    long long sign, offset;
    if (first == "acc") {
        sign = 1;
        offset = stoll(second) * (op == "+" ? 1 : -1);
    } else {
        sign = op == "+" ? 1 : -1;
        offset = stoll(first);
    } 

    string ifWord, name, comparison;
    long long threshold = 0;
    bool conditional = static_cast<bool>(parts >> ifWord);
    if (conditional) parts >> name >> comparison >> threshold;

    vector<pair<long long, long long>> previousRanges;
    previousRanges.reserve(currentRanges.size() * 2);
    auto addRange = [&](long long low, long long high) {
        if (low <= high) previousRanges.emplace_back(low, high);
    };

    for (auto [low, high] : currentRanges) {
        // Reverse the arithmetic for the branch that executes.
        long long previousLow = sign == 1 ? low - offset : offset - high;
        long long previousHigh = sign == 1 ? high - offset : offset - low;

        if (!conditional) {
            addRange(previousLow, previousHigh);
        } else if (comparison == "<") {
            // Executed: previous acc < threshold.
            addRange(previousLow, min(previousHigh, threshold - 1));
            // Skipped: previous acc >= threshold, value unchanged.
            addRange(max(low, threshold), high);
        } else if (comparison == ">") {
            addRange(max(previousLow, threshold + 1), previousHigh);
            addRange(low, min(high, threshold));
        } 
    }

    sort(previousRanges.begin(), previousRanges.end());
    vector<pair<long long, long long>> merged;
    for (auto [low, high] : previousRanges) {
        if (!merged.empty() &&
            (low <= merged.back().second ||
             (merged.back().second != numeric_limits<long long>::max() &&
              low == merged.back().second + 1))) {
            merged.back().second = max(merged.back().second, high);
        } else {
            merged.emplace_back(low, high);
        }
    }
    return merged;
}

void part2(){
    auto data = readInData();
    if (data.empty()) return;
    vector<pair<long long, long long>> currentRanges = {{itemNumber, itemNumber}};

    for (auto it = data.rbegin(); it != data.rend(); ++it) {
        currentRanges = reverseInstruction(*it, currentRanges);
    }

    long long count = 0;
    for (auto [low, high] : currentRanges) {
        count += high - low + 1;
    }
    cout << count << endl;
}
int main(){
    part2();
}