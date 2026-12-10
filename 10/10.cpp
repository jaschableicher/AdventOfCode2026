#include <vector>
#include <string>
#include <fstream>
#include <iostream>
#include <set>
#include <queue>
#include <unordered_map>
#include <array>
#include <utility>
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
        data[index].push_back(value);

    }
    return data;
}

vector<pair<int,int>> dirs = {{0,1},{0,-1},{1,0},{-1,0}};
int dfs(vector<string>& grid,set<pair<int,int>>& visited,queue<pair<int,int>> path, int row, int col){
    if(row>=grid.size()||col>=grid[0].size()) return 0;
    if(grid[row][col]=='#' || visited.contains({row,col})) return 0;
    visited.insert({row,col});
    path.emplace(row, col);
    if(grid[row][col]=='S') return path.size()-1;

    for(auto& dir : dirs){
        int res = dfs(grid, visited,path,row+dir.first,col+dir.second);
        if(res!=0) {

            return res;
        }
    }
    path.pop();

    return 0;
}

int calcSteps(vector<string>& grid){
    //Now first search for the @ signs, then using BFS or DFS (->check) search for the S
    //Can skip furst always
    long long totalSteps=0;
    for(int row = 1;row<grid.size()-1;++row){
        for(int col = 1;col<grid[0].size()-1;++col){
            if(grid[row][col]=='@'){
                set<pair<int,int>> visited;
                queue<pair<int,int>> path;
                int steps=dfs(grid,visited,path,row,col);
                totalSteps+=steps;
            }
        }
    }
    cout << "Result: " <<totalSteps << endl;

    return totalSteps;

}

void part1(){
    auto data = readInData();
    cout << data.size() << endl;
    long long steps = 1;

    for(auto& grid : data){
        steps*=calcSteps(grid);
    }

    cout << steps << endl;

}

using State = vector<pair<int,int>>;
int bfs(const vector<string>& grid, const State& starts){
     if (starts.empty()) return 0;

    // Give each open cell an integer ID.
    int rows = grid.size();
    int cols = grid[0].size();

    vector<vector<int>> id(rows, vector<int>(cols, -1));
    State cells;
    vector<int> shelters;

    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {
            if (grid[r][c] == '#') continue;

            id[r][c] = cells.size();
            cells.emplace_back(r, c);

            if (grid[r][c] == 'S')
                shelters.push_back(id[r][c]);
        }
    }

    int n = cells.size();

    vector<array<int, 4>> next(n);

    vector<array<vector<int>, 4>> previous(n);

    for (int cell = 0; cell < n; ++cell) {
        auto [r, c] = cells[cell];

        for (int d = 0; d < 4; ++d) {
            int nr = r + dirs[d].first;
            int nc = c + dirs[d].second;

            int destination = cell; // Blocked robots stay put.

            if (nr >= 0 && nr < rows &&
                nc >= 0 && nc < cols &&
                id[nr][nc] != -1) {
                destination = id[nr][nc];
            }

            next[cell][d] = destination;
            previous[destination][d].push_back(cell);
        }
    }

 
    vector<int> pairDistance(n * n, -1);
    queue<int> pendingPairs;

    for (int a : shelters) {
        for (int b : shelters) {
            int state = a * n + b;
            pairDistance[state] = 0;
            pendingPairs.push(state);
        }
    }

    while (!pendingPairs.empty()) {
        int state = pendingPairs.front();
        pendingPairs.pop();

        int a = state / n;
        int b = state % n;

        for (int d = 0; d < 4; ++d) {
            for (int pa : previous[a][d]) {
                for (int pb : previous[b][d]) {
                    int predecessor = pa * n + pb;

                    if (pairDistance[predecessor] != -1) continue;

                    pairDistance[predecessor] = pairDistance[state] + 1;
                    pendingPairs.push(predecessor);
                }
            }
        }
    }

 
    auto heuristic = [&](const vector<int>& positions) {
        int result = 0;

        for (size_t i = 0; i < positions.size(); ++i) {
            for (size_t j = i; j < positions.size(); ++j) {
                int distance =
                    pairDistance[positions[i] * n + positions[j]];

                if (distance == -1) return -1;
                result = max(result, distance);
            }
        }

        return result;
    };

    struct StateHash {
        size_t operator()(const vector<int>& positions) const {
            size_t hash = 0;
            for (int position : positions) {
                hash ^= std::hash<int>{}(position) + size_t{0x9e3779b9}
                        + (hash << 6) + (hash >> 2);
            }
            return hash;
        }
    };

    struct Node {
        int priority; // steps + heuristic
        int steps;
        vector<int> positions;

        bool operator<(const Node& other) const {
            if (priority != other.priority)
                return priority > other.priority;

            return steps < other.steps;
        }
    };

    vector<int> start;
    for (auto [r, c] : starts)
        start.push_back(id[r][c]);

    int initialEstimate = heuristic(start);
    if (initialEstimate == -1) return -1;

    priority_queue<Node> pending;
    unordered_map<vector<int>, int, StateHash> bestSteps;

    pending.push({initialEstimate, 0, start});
    bestSteps[start] = 0;

    while (!pending.empty()) {
        Node current = pending.top();
        pending.pop();

        if (bestSteps.at(current.positions) != current.steps)
            continue;

        if (current.priority == current.steps)
            return current.steps;

        for (int d = 0; d < 4; ++d) {
            vector<int> positions = current.positions;

            for (int& cell : positions)
                cell = next[cell][d];

            int steps = current.steps + 1;

            auto found = bestSteps.find(positions);
            if (found != bestSteps.end() && found->second <= steps)
                continue;

            int remaining = heuristic(positions);
            if (remaining == -1) continue;

            bestSteps[positions] = steps;
            pending.push({steps + remaining, steps, positions});
        }
    }

    return -1;
}
int calcSteps2(vector<string>& grid){
    State starts;

    for(int row = 1;row<grid.size()-1;++row){
        for(int col = 1;col<grid[0].size()-1;++col){
            if(grid[row][col]=='@'){
                starts.emplace_back(row, col);
            }
        }
    }
    return bfs(grid, starts);
}

void part2(){
    auto data = readInData();

    long long steps=1;
    for(auto& grid : data){
        int minimum = calcSteps2(grid);
        cout << "Minimum: " << minimum << endl;
        steps *= minimum;
    }
    cout << steps << endl;
}
int main(){
    part2();
    return 0;
}
