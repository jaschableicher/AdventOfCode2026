#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <unordered_map>
#include <map>
#include <stdexcept>
#include <utility>
#include <boost/multiprecision/cpp_int.hpp>
using namespace std;

// Exact fractions prevent rounding while combining midpoint equations.
using Number = boost::multiprecision::cpp_rational;
using Point = pair<Number, Number>;

unordered_map<string, Point> readInData(){
    ifstream id_file("07.txt");
    if(!id_file.is_open()){
        throw runtime_error("Error opening 07.txt");
    }

    struct Equation {
        map<int, Number> coefficients;
        Point result = {0, 0};
    };

    unordered_map<string, int> ids;
    map<int, Equation> equations;
    auto get_id = [&](const string& name){
        int next = static_cast<int>(ids.size());
        return ids.emplace(name, next).first->second;
    };

    // Subtract a multiple of one equation from another, for both x and y.
    auto subtract = [](Equation& target, const Equation& source, const Number& factor){
        for(const auto& [id, coefficient] : source.coefficients){
            auto& value = target.coefficients[id];
            value -= factor * coefficient;
            if(value == 0) target.coefficients.erase(id);
        }
        target.result.first -= factor * source.result.first;
        target.result.second -= factor * source.result.second;
    };

    string value;
    while(getline(id_file, value)){
        if(value.find_first_not_of(" \t\r") == string::npos) continue;

        istringstream line(value);
        string key, is, keyword;
        if(!(line >> key >> is >> keyword) || is != "is"){
            throw runtime_error("Invalid statement: " + value);
        }

        Equation equation;
        int id = get_id(key);
        char comma;
        long long x, y;
        if(keyword == "at"){
            if(!(line >> x >> comma >> y) || comma != ','){
                throw runtime_error("Invalid coordinates: " + value);
            }
            // A = (x, y)
            equation.coefficients[id] += 1;
            equation.result = {x, y};
        }else if(keyword == "between"){
            string first, and_word, second;
            if(!(line >> first >> and_word >> second) || and_word != "and"){
                throw runtime_error("Invalid midpoint: " + value);
            }
            // A = (B + C) / 2  becomes  2*A - B - C = 0.
            equation.coefficients[id] += 2;
            equation.coefficients[get_id(first)] -= 1;
            equation.coefficients[get_id(second)] -= 1;
        }else{
            istringstream offset(keyword);
            string from, reference;
            if(!(offset >> x >> comma >> y) || comma != ',' ||
               !(line >> from >> reference) || from != "from"){
                throw runtime_error("Invalid offset: " + value);
            }
            // A = B + (x, y)  becomes  A - B = (x, y).
            equation.coefficients[id] += 1;
            equation.coefficients[get_id(reference)] -= 1;
            equation.result = {x, y};
        }
        for(auto it = equation.coefficients.begin(); it != equation.coefficients.end();){
            if(it->second == 0) it = equation.coefficients.erase(it);
            else ++it;
        }

        // Combine this clue with earlier clues as soon as it is read.
        // Unlike the previous map, this preserves multiple clues for one name.
        bool stored = false;
        while(!equation.coefficients.empty()){
            int pivot = equation.coefficients.begin()->first;
            Number factor = equation.coefficients.begin()->second;
            auto existing = equations.find(pivot);
            if(existing != equations.end()){
                subtract(equation, existing->second, factor);
            }else{
                for(auto& [variable, coefficient] : equation.coefficients){
                    coefficient /= factor;
                }
                equation.result.first /= factor;
                equation.result.second /= factor;
                equations.emplace(pivot, std::move(equation));
                stored = true;
                break;
            }
        }
        if(!stored &&
           (equation.result.first != 0 || equation.result.second != 0)){
            throw runtime_error("Contradictory clues: " + value);
        }
    }

    // Work backwards through the equations to remove the remaining pivots.
    // Free variables are retained: missing endpoints do not prevent us from
    // finding their midpoint if other clues uniquely determine that midpoint.
    for(auto current = equations.rbegin(); current != equations.rend(); ++current){
        int pivot = current->first;
        for(auto earlier = equations.begin(); earlier->first < pivot; ++earlier){
            auto coefficient = earlier->second.coefficients.find(pivot);
            if(coefficient != earlier->second.coefficients.end()){
                Number factor = coefficient->second;
                subtract(earlier->second, current->second, factor);
            }
        }
    }

    unordered_map<string, Point> coordinates;
    for(const auto& [name, id] : ids){
        auto equation = equations.find(id);
        if(equation != equations.end() && equation->second.coefficients.size() == 1){
            coordinates[name] = equation->second.result;
        }
    }
    return coordinates;
}

void part1(){
    auto coordinates = readInData();
    for(const string key : {"SHOVEL", "X"}){
        auto point = coordinates.find(key);
        if(point == coordinates.end()){
            throw runtime_error(key + " could not be uniquely resolved from the input");
        }
        cout << point->second.first << "," << point->second.second << '\n';
    }
}

int main(){
    try{
        part1();
    }catch(const exception& error){
        cerr << error.what() << '\n';
        return 1;
    }
}
