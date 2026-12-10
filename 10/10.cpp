#include <vector>
#include <string>
#include <fstream>
#include <iostream>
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
        cout << value << endl;
        data[index].push_back(value);

    }
    return data;
}

void part1(){
    auto data = readInData();
    cout<<data.size()<<endl;

}
int main(){
    part1();
    return 0;
}