#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <unordered_map>
#include <map>
#include <stdexcept>
#include <algorithm>
#include <cstdint>
using namespace std;


string seed="cdnbhrvq";

uint64_t password_start = 1290ULL + 100000000000000ULL;
uint64_t password_length = 16;

uint64_t lengthAfter(uint64_t iteration){
    return seed.size() + iteration * (iteration + 1) / 2;
}

char characterAt(uint64_t index){
    if(index < seed.size()) return seed[index];

    // Find the iteration whose appended block contains this index.
    uint64_t low = 1, high = 1;
    while(lengthAfter(high) <= index) high *= 2;
    while(low < high){
        uint64_t middle = low + (high - low) / 2;
        if(lengthAfter(middle) > index) high = middle;
        else low = middle + 1;
    }

    uint64_t blockStart = lengthAfter(low - 1);
    uint64_t offset = index - blockStart;
    uint64_t sourceIndex = 2 * low - 2 - offset;
    return characterAt(sourceIndex);
}

string part1(){
    string password;
    password.reserve(password_length);
    for(uint64_t i = 0; i < password_length; ++i)
        password += characterAt(password_start - 1 + i);
    return password;
}

int main(){
    cout << part1() << endl;
    cout << (part1() == "dceacbed") << endl; // From example solution to test

}