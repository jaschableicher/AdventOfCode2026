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
    auto data = readInData();
    int cols = data[0].size();
    int rows= data.size();

    int valid_squares = 0;
   
    //Via tree
    std::vector<uint8_t> hasTree(rows * cols, 0);
    std::vector<std::pair<int, int>> trees;
    //fill tree
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {
            if (data[r][c] == '#') {
                hasTree[r * cols + c] = 1;
                trees.emplace_back(r, c);
            }
        }
    }
    auto isTree = [&](int r, int c) -> bool {
        return r >= 0 && r < rows && c >= 0 && c < cols && hasTree[r * cols + c] != 0;
    };

    // 1. Pick every tree as the starting corner (r, c)
    for (const auto& [r, c] : trees) {
        // 2. Iterate over 2D step vector (dr, dc) instead of a 1D ize
        for (int dr = 0; dr < rows - r; ++dr) {
            for (int dc = 1; dc < cols - c; ++dc) {
                int r2 = r + dr;
                int r3 = r+dr+dc;
                int r4 = r+dc;

                int c2= c+dc;
                int c3=c+dc-dr;
                int c4 = c-dr;
                if (isTree(r2, c2) && isTree(r3, c3) && isTree(r4, c4)) {
                    ++valid_squares;
                }
            }

        }
    }
    return valid_squares;
}
//To same color always six
int main(){
    //std::cout << part1() << std::endl;
    std::cout << part2() << std::endl;
}