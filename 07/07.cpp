#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>
#include <queue>
#include <cstdint>
#include <stdexcept>
#include <utility>
using namespace std;

using Point = pair<int64_t, int64_t>;

unordered_map<string, Point> readInData(){
    ifstream id_file("07.txt");
    if(!id_file.is_open()){
        throw runtime_error("Error opening 07.txt");
    }

    struct UnfinishedCoordinate {
        string first;
        string second; // Empty for a relative coordinate.
        Point offset;
    };

    unordered_map<string, Point> coordinates;
    unordered_map<string, UnfinishedCoordinate> unfinished_coordinates;
    unordered_map<string, vector<string>> waiting_for;
    queue<string> finished;

    // Resolve an entry only when all of its reference coordinates are known.
    auto try_resolve = [&](const string& key){
        auto entry = unfinished_coordinates.find(key);
        if(entry == unfinished_coordinates.end()) return;

        const auto& info = entry->second;
        auto first = coordinates.find(info.first);
        if(first == coordinates.end()) return;

        Point result;
        if(info.second.empty()){
            result = {first->second.first + info.offset.first,
                      first->second.second + info.offset.second};
        }else{
            auto second = coordinates.find(info.second);
            if(second == coordinates.end()) return;
            result = {(first->second.first + second->second.first) / 2,
                      (first->second.second + second->second.second) / 2};
        }

        coordinates[key] = result;
        unfinished_coordinates.erase(entry);
        finished.push(key);
    };

    string value;
    while(getline(id_file, value)){
        if(value.empty()) continue;

        istringstream line(value);
        string key, is, keyword;
        if(!(line >> key >> is >> keyword) || is != "is"){
            throw runtime_error("Invalid statement: " + value);
        }

        char comma;
        Point point;
        if(keyword == "at"){
            if(!(line >> point.first >> comma >> point.second) || comma != ','){
                throw runtime_error("Invalid coordinates: " + value);
            }
            coordinates[key] = point;
            finished.push(key);
        }else{
            UnfinishedCoordinate info;
            if(keyword == "between"){
                string and_word;
                if(!(line >> info.first >> and_word >> info.second) || and_word != "and"){
                    throw runtime_error("Invalid midpoint: " + value);
                }
            }else{
                istringstream offset(keyword);
                string from;
                if(!(offset >> info.offset.first >> comma >> info.offset.second) || comma != ',' ||
                   !(line >> from >> info.first) || from != "from"){
                    throw runtime_error("Invalid offset: " + value);
                }
            }

            unfinished_coordinates[key] = info;
            if(coordinates.find(info.first) == coordinates.end()){
                waiting_for[info.first].push_back(key);
            }
            if(!info.second.empty() && coordinates.find(info.second) == coordinates.end()){
                waiting_for[info.second].push_back(key);
            }
            try_resolve(key);
        }

        // A newly known point may unlock a whole chain of waiting entries.
        while(!finished.empty()){
            string key_finished = finished.front();
            finished.pop();
            auto waiting = waiting_for.find(key_finished);
            if(waiting == waiting_for.end()) continue;

            for(const auto& dependent : waiting->second){
                try_resolve(dependent);
            }
            waiting_for.erase(waiting);
        }
    }
    return coordinates;
}

void part1(){
    auto coordinates = readInData();
    auto shovel = coordinates.find("SHOVEL");
    if(shovel == coordinates.end()){
        throw runtime_error("SHOVEL could not be resolved from the input");
    }
    cout << shovel->second.first << "," << shovel->second.second << '\n';
}

int main(){
    try{
        part1();
    }catch(const exception& error){
        cerr << error.what() << '\n';
        return 1;
    }
}
