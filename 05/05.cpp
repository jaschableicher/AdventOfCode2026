#include <iostream>
#include <string>
#include <vector>
#include <unordered_set>
#include <queue>
#include <algorithm>
using namespace std;

// Button pressed [X] --> if val is 0 val is now X if val is Y val is now YX
// [*X] Multiplies displayed number by X
//[/X] divides by X, rounded down
// [X->Y] when pressed, replaces all instances of X with Y e.g. val is 101  [1->8] val=808
// [oct] replaces digits with octal representation (e.g from 123 to 255)
//[bksp] Removes right most digit if 0 leaves at 0 / if last digit, changes from X to 0

vector<string> buttons = {"[0->9]", "[bksp]", "[1->9]", "[/2]", "[oct]", "[3]", "[2]", "[*9]", "[*5]"};

long long  applybutton(long long val, int index){
    switch(index){
        case 0: {
            //Go through and change all 0 to nine
            string s = to_string(val);
            replace(s.begin(),s.end(),'0','9');
            return stoll(s);
        }
        case 1:{
            //Remove last digit
            if(val<10) return 0;
            val/=10;
            return val;
        }
        case 2:{
            //Change 1 to 9
            string s = to_string(val);
            replace(s.begin(),s.end(),'1','9');
            return stoll(s);
        }
        case 3:{
            //Divide by 2
            return val/2;
        }
        case 4: {
            //Change to oct display
            int oct = 0;
            int place = 1;

            while (val != 0) {
                int remainder = val % 8;
                oct += remainder * place;
                place *= 10;
                val /= 8;
            }

            return oct;
        }
        case 5:
            //Add three
            if(val==0) return 3;
            val*=10;
            val+=3;
            return val;
        case 6:{
            //Add two
            if(val==0) return 2;
            val*=10;
            val+=2;
            return val;
        }
        case 7:{
            //Multiply by 9
            return val*9;
        }
        case 8:{
            //Multiply by 5
            return val*5;
        }
    }   
    return 0;
}
void part1(){
     queue<pair<long long, int>> q;
    unordered_set<long long> visited;
    q.push({0, 0});
    visited.insert(0);

    long long sum = 0;

    while (!q.empty()) {
        auto [num, depth] = q.front();
        q.pop();
        if(depth ==3) continue;

        for(int button = 0; button < 9;button++){
            long long next = applybutton(num,button);
            if(visited.insert(next).second){
                sum+=next;
                q.push({next,depth+1});
            }
        }
    }
    cout << sum << endl;
}

void part2(){
    queue<int> q;
    bool visited[10000]={};

    q.push(0);
    long long sum=0;
    while(!q.empty()){
        int num=q.front();
        q.pop();

        for(int button=0;button<9;++button){
            long long next=applybutton(num,button);
            if(next>9999) continue;
            if(!visited[next]){
                visited[next]=true;
                sum+=next;
                q.push(next);
            }
        }
    }
    cout << sum << endl;
}
int main(){
   part2();
}