#include <iostream>
#include <fstream>
#include <string>
#include <unordered_map>
#include <algorithm>
#include <vector>
#include <unordered_set>

using namespace std;
//Read in the 01.txt file as a vector

vector<vector<char>> readInData(){

    //Read in file
    std::ifstream id_file("03.txt");
    if(!id_file.is_open()){
        std::cerr<<"Error opening file" << std::endl;
        return {};
    }
    string value;
    vector<vector<char>> data;
    int index=0;
    while(id_file >> value){
        data.push_back({});
        for(const char c:value){
            data[index].push_back(c);
        }
        index++;
    }
    cout << "Data size: " << data.size() << " rows\n";
    for(size_t row = 0; row < data.size(); ++row){
        cout << "Row " << row << " (size " << data[row].size() << "): ";
        for(char c : data[row]){
            cout << c;
        }
        cout << '\n';
    }
    return data;
}
int part1(){
    auto data = readInData();
    int cols = data[0].size();
    int rows= data.size();

    int valid_squares = 0;
    for(int i = 0; i<rows;++i){
        for(int j=0;j<cols;++j){
            if(data[i][j]=='#'){
                int max_size = min(rows-1-i,cols-1-j);
                for(int size=1;size<max_size+1;size++){
                    bool top_right = data[i][j+size]=='#';
                    bool bottom_right = data[i+size][j+size]=='#';
                    bool bottom_left = data[i+size][j]=='#';
                    if(top_right && bottom_right && bottom_left) {valid_squares++;};
                }
            }
        }
    }
    return valid_squares;

}
int part2(){
    return 0;
}
//To same color always six
int main(){
    //std::cout << part1() << std::endl;
    std::cout << part1() << std::endl;
}