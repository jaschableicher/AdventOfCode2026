#include <iostream>
#include <fstream>
#include <sstream>

#include <string>
#include <unordered_map>
#include <algorithm>
#include <vector>
#include <unordered_set>
#include <queue>
#include <cstdint>
#include <utility>
using namespace std;

using Graph = unordered_map<int, unordered_set<int>>;
using Point = pair<int, int>;
unordered_map<int,unordered_set<int>> readInData(){

    //Read in file
    std::ifstream id_file("06.txt");
    if(!id_file.is_open()){
        std::cerr<<"Error opening file" << std::endl;
        return {};
    }
    string value;
    unordered_map<int,unordered_set<int>> data;
    while(id_file >> value){
        for (char& c : value) {
            if (c == '-' || c == ',')
                c = ' ';
        }

        stringstream ss(value);
        int u, v;

        if (!(ss >> u))
            continue;

        data[u];

        while (ss >> v) {
            data[u].insert(v);
            data[v].insert(u);
        }
    }
    return data;
}


void part1(){
    auto data = readInData();
    

    queue<int> q;
    unordered_set<int> visited;
   
    for(const auto& [node, neighbors]:data){
        if(neighbors.size()<4){
            q.push(node);
            visited.insert(node);
        }
    }
    int center=-1;
    while(!q.empty()){
        int current = q.front();
        q.pop();
        center=current;

        for(int neighbor : data.at(current)){
            if(visited.insert(neighbor).second){
                q.push(neighbor);
            }
        }
    }
    cout << center << endl;
}

unordered_map<int, int> bfs(const Graph& graph, int start) {
    unordered_map<int, int> dist;
    queue<int> q;

    dist[start] = 0;
    q.push(start);

    while (!q.empty()) {
        int u = q.front();
        q.pop();

        for (int v : graph.at(u)) {
            if (!dist.count(v)) {
                dist[v] = dist[u] + 1;
                q.push(v);
            }
        }
    }

    return dist;
}


void part2(){
    auto graph = readInData();
    int A = -1;

    for (const auto& [id, neighbors] : graph) {
        if (neighbors.size() == 2) {
            A = id;
            break;
        }
    }

    if (A == -1) {
        cerr << "No corner found\n";
        return;
    }

    auto distA = bfs(graph, A);

    // Find the clos est other corner B
    int B = -1;
    int L = INT32_MAX;

    for (const auto& [id, neighbors] : graph) {
        if (id != A && neighbors.size() == 2) {
            if (distA.at(id) < L) {
                L = distA.at(id);
                B = id;
            }
        }
    }

    if (B == -1) {
        cerr << "No second corner found\n";
        return;
    }

    auto distB = bfs(graph, B);

    // Reconstruct relative coordinates
    unordered_map<int, Point> coords;

    for (const auto& [id, neighbors] : graph) {
        int x = (distA.at(id) - distB.at(id) + L) / 2;
        int y = distA.at(id) - x;

        coords[id] = {x, y};
    }

    // Required coordinates
    const Point p1 = {47, 30};
    const Point p2 = {29, 59};
    const Point p3 = {56, 35};
    const int target = 2026;

    // Try all eight orientations
    for (bool swapped : {false, true}) {
        for (int sx : {-1, 1}) {
            for (int sy : {-1, 1}) {

                auto transform = [&](Point p) -> Point {
                    auto [x, y] = p;

                    if (swapped)
                        swap(x, y);

                    return {sx * x, sy * y};
                };

                // Determine translation using light 1
                auto [x1, y1] = transform(coords.at(1));

                int dx = p1.first - x1;
                int dy = p1.second - y1;

                auto position = [&](int id) -> Point {
                    auto [x, y] = transform(coords.at(id));
                    return {x + dx, y + dy};
                };

                // Check whether orientation is correct
                if (position(2) == p2 &&
                    position(3) == p3) {

                    auto [x, y] = position(target);

                    cout << x << "," << y << '\n';

                    return;
                }
            }
        }
    }
}

//First test answer must be six!
int main(){
    part2();
}