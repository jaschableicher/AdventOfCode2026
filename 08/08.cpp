#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <unordered_map>
#include <map>
#include <stdexcept>
#include <algorithm>
using namespace std;


string seed="cdnbhrvq";

int password_start =1290;
int password_length = 16;

string part1(){
    string hash=seed;

    int currentN=1;//For position+ length
    while(hash.size()<password_length+password_start-1){
        //index starts at currentN -1 length is currentN
        string copied_string = hash.substr(currentN-1,currentN);
        ranges::reverse(copied_string);
        hash.append(copied_string);
        currentN++;
    }

    return hash.substr(password_start-1,password_length);
}

int main(){
    cout << part1() << endl;
    cout << (part1() == "dceacbed") << endl; // From example solution to test

}