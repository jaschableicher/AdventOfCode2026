#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>
#include <stdexcept>
#include <algorithm>
#include <cstdint>
#include <array>
#include <queue>
#include <functional>
#include <numeric>

std::vector<std::string> readInData(){

    //Read in file
    std::ifstream id_file("09.txt");
    if(!id_file.is_open()){
        std::cerr<<"Error opening file" << std::endl;
        return {};
    }
    std::string value;
    std::vector<std::string> data;
    while(id_file >> value){
        data.push_back(value);
    }
    return data;
}

constexpr int up = 1 << 0;
constexpr int right = 1 << 1;
constexpr int down = 1 << 2;
constexpr int left = 1 << 3;

struct Trace {
    char symbol;
    int openings;
    int printTime;
};

constexpr std::array<Trace, 6> traces{{
    {'|', up | down, 2},
    {'-', left | right, 3},
    {'F', down | right, 5},
    {'7', down | left, 7},
    {'L', up | right, 11},
    {'J', up | left, 13},
}};

constexpr std::array<std::pair<int, int>, 4> offsets{{
    {-1, 0}, {0, 1}, {1, 0}, {0, -1},
}};
void part1(){
    auto board = readInData();
    if(board.empty() || board.front().empty()){
        throw std::runtime_error("Empty board");
    }
    const int rows = static_cast<int>(board.size());
    const int cols = static_cast<int>(board.front().size());
    const auto inside = [=](int row, int col) {
        return row >= 0 && row < rows && col >= 0 && col < cols;
    };
    std::array<Trace, 256> bySymbol{};
    for (const Trace& trace : traces) {
        bySymbol[static_cast<unsigned char>(trace.symbol)] = trace;
    }
    std::queue<std::pair<int, int>> pending;
    for (int row = 0; row < rows; ++row) {
        for (int col = 0; col < cols; ++col) {
            if (board[row][col] == '.') {
                pending.emplace(row, col);
            }
        }
    }
    while (!pending.empty()) {
        const auto [row, col] = pending.front();
        pending.pop();
        if (board[row][col] != '.') {
            continue;
        }

        int required = 0;
        int blocked = 0;
        for (int direction = 0; direction < 4; ++direction) {
            const auto [dr, dc] = offsets[direction];
            const int nr = row + dr;
            const int nc = col + dc;
            const char neighbor = inside(nr, nc) ? board[nr][nc] : '#';
            if (neighbor == '.') {
                continue;
            }

            const int opposite = (direction + 2) % 4;
            const int neighborOpenings = bySymbol[static_cast<unsigned char>(neighbor)].openings;
            if ((neighborOpenings & (1 << opposite)) != 0) {
                required |= 1 << direction;
            } else {
                blocked |= 1 << direction;
            }
        }

        char unique = '.';
        for (const Trace& trace : traces) {
            if ((trace.openings & required) != required || (trace.openings & blocked) != 0) {
                continue;
            }
            if (unique != '.') {
                unique = '.';
                break;
            }
            unique = trace.symbol;
        }
        if (unique == '.') {
            continue;
        }

        board[row][col] = unique;
        for (const auto& [dr, dc] : offsets) {
            const int nr = row + dr;
            const int nc = col + dc;
            if (inside(nr, nc) && board[nr][nc] == '.') {
                pending.emplace(nr, nc);
            }
        }
    }

    long long total = 0;
    for (int row = 0; row < rows; ++row) {
        for (int col = 0; col < cols; ++col) {
            const auto symbol = static_cast<unsigned char>(board[row][col]);
            total += bySymbol[symbol].printTime * (1LL + row + 1000LL * col);
        }
    }
    std::cout<< total <<std::endl;
}


std::vector<std::string> repairBoard(std::vector<std::string> board){
    if(board.empty() || board.front().empty()){
        throw std::runtime_error("Empty board");
    }
    const int rows = static_cast<int>(board.size());
    const int cols = static_cast<int>(board.front().size());
    const int cells = rows * cols;
    int traceCount = 0;

    // Each bit represents a possible trace; bit 6 represents an empty # cell.
    using Domains = std::vector<unsigned char>;
    Domains initial(cells);
    std::vector<std::array<int, 4>> neighbors(cells);
    std::array<int, 4> openMasks{};
    for(int direction = 0; direction < 4; ++direction){
        for(int t = 0; t < 6; ++t){
            if(traces[t].openings & (1 << direction)) openMasks[direction] |= 1 << t;
        }
    }
    for(int row = 0; row < rows; ++row){
        if(static_cast<int>(board[row].size()) != cols){
            throw std::runtime_error("Board is not rectangular");
        }
        for(int col = 0; col < cols; ++col){
            int id = row * cols + col;
            char symbol = board[row][col];
            if(symbol == '#') initial[id] = 1 << 6;
            else if(symbol == '.') initial[id] = (1 << 6) - 1;
            else{
                for(int t = 0; t < 6; ++t){
                    if(traces[t].symbol == symbol) initial[id] = 1 << t;
                }
                if(initial[id] == 0) throw std::runtime_error("Unknown trace symbol");
            }
            if(symbol != '#') ++traceCount;
            for(int direction = 0; direction < 4; ++direction){
                auto [dr, dc] = offsets[direction];
                int nr = row + dr, nc = col + dc;
                neighbors[id][direction] = nr >= 0 && nr < rows && nc >= 0 && nc < cols
                    ? nr * cols + nc : -1;
            }
        }
    }
    if(traceCount == 0) throw std::runtime_error("Board has no traces");

    auto propagate = [&](Domains& domains){
        std::queue<int> pending;
        std::vector<bool> queued(cells, true);
        for(int id = 0; id < cells; ++id) pending.push(id);
        auto enqueue = [&](int id){
            if(id >= 0 && !queued[id]){
                queued[id] = true;
                pending.push(id);
            }
        };
        auto changed = [&](int id){
            enqueue(id);
            for(int neighbor : neighbors[id]) enqueue(neighbor);
        };

        while(true){
            // Every opening must match an opening on the adjacent cell.
            while(!pending.empty()){
                int id = pending.front();
                pending.pop();
                queued[id] = false;
                int allowed = domains[id];
                for(int direction = 0; direction < 4; ++direction){
                    int neighbor = neighbors[id][direction];
                    int other = neighbor < 0 ? 1 << 6 : domains[neighbor];
                    int opposite = (direction + 2) % 4;
                    if(!(other & openMasks[opposite])) allowed &= ~openMasks[direction];
                    if(!(other & (127 ^ openMasks[opposite]))) allowed &= openMasks[direction];
                }
                if(allowed == 0) return false;
                if(allowed != domains[id]){
                    domains[id] = allowed;
                    changed(id);
                }
            }

            // Join connections that every remaining candidate already requires.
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
                for(int direction : {1, 2}){
                    int neighbor = neighbors[id][direction];
                    if(neighbor < 0 || (domains[id] & (127 ^ openMasks[direction]))) continue;
                    int a = root(id), b = root(neighbor);
                    if(a == b){
                        // A closed component cannot later connect to any other trace.
                        if(size[a] != traceCount) return false;
                    }else{
                        if(size[a] < size[b]) std::swap(a, b);
                        parent[b] = a;
                        size[a] += size[b];
                    }
                }
            }

            // Forbid any optional edge that would close a loop too early.
            for(int id = 0; id < cells; ++id){
                for(int direction : {1, 2}){
                    int neighbor = neighbors[id][direction];
                    if(neighbor < 0 || !(domains[id] & openMasks[direction]) ||
                       !(domains[id] & (127 ^ openMasks[direction]))) continue;
                    int a = root(id);
                    if(a != root(neighbor) || size[a] == traceCount) continue;
                    int opposite = (direction + 2) % 4;
                    domains[id] &= ~openMasks[direction];
                    domains[neighbor] &= ~openMasks[opposite];
                    if(!domains[id] || !domains[neighbor]) return false;
                    changed(id);
                    changed(neighbor);
                }
            }
            if(!pending.empty()) continue;

            // Even the still-possible connections must reach every trace.
            int start = 0;
            while(domains[start] == (1 << 6)) ++start;
            std::vector<bool> visited(cells, false);
            std::queue<int> reachable;
            reachable.push(start);
            visited[start] = true;
            int count = 0;
            while(!reachable.empty()){
                int id = reachable.front();
                reachable.pop();
                ++count;
                for(int direction = 0; direction < 4; ++direction){
                    int neighbor = neighbors[id][direction];
                    if(neighbor >= 0 && !visited[neighbor] && (domains[id] & openMasks[direction])){
                        visited[neighbor] = true;
                        reachable.push(neighbor);
                    }
                }
            }
            return count == traceCount;
        }
    };

    std::function<bool(Domains&)> solve = [&](Domains& domains){
        if(!propagate(domains)) return false;
        int choice = -1, fewest = 7;
        for(int id = 0; id < cells; ++id){
            int count = 0;
            for(int bits = domains[id]; bits; bits &= bits - 1) ++count;
            if(count > 1 && count < fewest){
                choice = id;
                fewest = count;
            }
        }
        if(choice == -1) return true;
        for(int t = 0; t < 6; ++t){
            if(!(domains[choice] & (1 << t))) continue;
            Domains attempt = domains;
            attempt[choice] = 1 << t;
            if(solve(attempt)){
                domains = std::move(attempt);
                return true;
            }
        }
        return false;
    };
    if(!solve(initial)) throw std::runtime_error("No single-loop repair exists");
    for(int id = 0; id < cells; ++id){
        if(initial[id] == (1 << 6)) continue;
        for(int t = 0; t < 6; ++t){
            if(initial[id] == (1 << t)) board[id / cols][id % cols] = traces[t].symbol;
        }
    }
    return board;
}

void part2(){
    auto board = repairBoard(readInData());
    long long total = 0;
    for(int row = 0; row < static_cast<int>(board.size()); ++row){
        for(int col = 0; col < static_cast<int>(board[row].size()); ++col){
            for(const auto& trace : traces){
                if(board[row][col] == trace.symbol){
                    total += trace.printTime * (1LL + row + 1000LL * col);
                }
            }
        }
    }
    std::cout << total << '\n';
}

int main(){
    try{
        part1();
        part2();
    }catch(const std::exception& error){
        std::cerr << error.what() << '\n';
        return 1;
    }
    return 0;
}
