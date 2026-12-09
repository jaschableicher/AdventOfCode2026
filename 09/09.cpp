#include <array>
#include <fstream>
#include <iostream>
#include <numeric>
#include <stdexcept>
#include <string>
#include <vector>

using Board = std::vector<std::string>;

// Directions: up, right, down, left. Each opening occupies one bit.
constexpr std::array<int, 4> dr{-1, 0, 1, 0}, dc{0, 1, 0, -1};
enum Opening { up = 1, right = 2, down = 4, left = 8 };
constexpr char symbols[] = "|-F7LJ#";
constexpr std::array<int, 7> openings{up | down, left | right, down | right,
                                      down | left, up | right, up | left, 0};
constexpr std::array<int, 7> printTimes{2, 3, 5, 7, 11, 13, 0};
constexpr int empty = 1 << 6, all = (1 << 7) - 1;

Board readInData(){
    std::ifstream file("09.txt");
    if(!file) throw std::runtime_error("Cannot open 09.txt");
    Board board;
    for(std::string row; file >> row;) board.push_back(row);
    if(board.empty()) throw std::runtime_error("Empty board");
    return board;
}

Board repairBoard(Board board, bool singleLoop = true){
    if(board.empty() || board.front().empty()) throw std::runtime_error("Empty board");
    const int rows = board.size(), cols = board.front().size(), cells = rows * cols;
    std::vector<int> possible(cells);
    std::vector<std::array<int, 4>> neighbors(cells);
    std::array<int, 4> openMask{};
    int traceCount = 0;
    for(int d = 0; d < 4; ++d){
        for(int t = 0; t < 6; ++t){
            if(openings[t] & (1 << d)) openMask[d] |= 1 << t;
        }
    }
    for(int r = 0; r < rows; ++r){
        if(static_cast<int>(board[r].size()) != cols) throw std::runtime_error("Unequal row lengths");
        for(int c = 0; c < cols; ++c){
            int id = r * cols + c;
            char ch = board[r][c];
            if(ch == '.') possible[id] = empty - 1;
            else{
                auto t = std::string(symbols).find(ch);
                if(t == std::string::npos) throw std::runtime_error("Unknown board symbol");
                possible[id] = 1 << t;
            }
            traceCount += ch != '#';
            for(int d = 0; d < 4; ++d){
                int nr = r + dr[d], nc = c + dc[d];
                neighbors[id][d] = nr >= 0 && nr < rows && nc >= 0 && nc < cols
                    ? nr * cols + nc : -1;
            }
        }
    }
    if(!traceCount) throw std::runtime_error("Board has no traces");

    bool changed = true;
    while(changed){
        changed = false;
        // Remove shapes that cannot match a neighbouring cell.
        for(int id = 0; id < cells; ++id){
            int before = possible[id];
            for(int d = 0; d < 4; ++d){
                int next = neighbors[id][d];
                int other = next < 0 ? empty : possible[next];
                int opposite = (d + 2) % 4;
                if(!(other & openMask[opposite])) possible[id] &= ~openMask[d];
                if(!(other & (all ^ openMask[opposite]))) possible[id] &= openMask[d];
            }
            if(!possible[id]) throw std::runtime_error("Conflicting traces");
            changed |= before != possible[id];
        }
        if(changed || !singleLoop) continue;

        // Group cells joined by openings required by every remaining shape.
        std::vector<int> parent(cells), size(cells, 1);
        std::iota(parent.begin(), parent.end(), 0);
        auto root = [&](int id){
            while(parent[id] != id){
                parent[id] = parent[parent[id]];
                id = parent[id];
            }
            return id;
        };
        for(int id = 0; id < cells; ++id){
            for(int d : {1, 2}){
                int next = neighbors[id][d];
                if(next < 0 || (possible[id] & (all ^ openMask[d]))) continue;
                int a = root(id), b = root(next);
                if(a == b){
                    if(size[a] != traceCount) throw std::runtime_error("Separate closed loop");
                }else{
                    if(size[a] < size[b]) std::swap(a, b);
                    parent[b] = a;
                    size[a] += size[b];
                }
            }
        }
        // Joining the ends of one path would close a loop. Allow that only
        // when the path already contains every trace on the board.
        for(int id = 0; id < cells; ++id){
            for(int d : {1, 2}){
                int next = neighbors[id][d];
                if(next < 0 || !(possible[id] & openMask[d]) ||
                   !(possible[id] & (all ^ openMask[d]))) continue;
                int a = root(id);
                if(a != root(next) || size[a] == traceCount) continue;
                possible[id] &= ~openMask[d];
                possible[next] &= ~openMask[(d + 2) % 4];
                changed = true;
            }
        }
    }

    for(int id = 0; id < cells; ++id){
        int candidates = possible[id];
        if(candidates & (candidates - 1)){
            if(singleLoop) throw std::runtime_error("Deductions left ambiguous traces");
            continue;
        }
        for(int t = 0; t < 7; ++t){
            if(candidates == (1 << t)) board[id / cols][id % cols] = symbols[t];
        }
    }
    return board;
}

long long printingTime(const Board& board){
    long long total = 0;
    for(int r = 0; r < static_cast<int>(board.size()); ++r){
        for(int c = 0; c < static_cast<int>(board[r].size()); ++c){
            for(int t = 0; t < 7; ++t){
                if(board[r][c] == symbols[t]) total += printTimes[t] * (1LL + r + 1000LL * c);
            }
        }
    }
    return total;
}

int main(){
    try{
        auto board = readInData();
        std::cout << printingTime(repairBoard(board, false)) << '\n';
        std::cout << printingTime(repairBoard(board, true)) << '\n';
    }catch(const std::exception& error){
        std::cerr << error.what() << '\n';
        return 1;
    }
    return 0;
}
