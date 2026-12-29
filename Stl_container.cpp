#include <iostream>
#include <string>
#include <vector>
#include <list>
#include <deque>
#include <map>
#include <unordered_map>
#include <set>
using namespace std;

int main() {
    
    vector<int> v = {5, 2, 8};
    v.push_back(10);
    cout << "Vector: ";
    for (int x : v) cout << x << " ";
    cout << endl;

    list<string> l = {"b", "c"};
    l.push_front("a");
    cout << "List: ";
    for (string s : l) cout << s << " ";
    cout << endl;

    deque<int> d = {2, 3};
    d.push_front(1);
    d.push_back(4);
    cout << "Deque: ";
    for (int x : d) cout << x << " ";
    cout << endl;
    
    set<int> st = {4, 1, 4, 2, 1};   
    cout << "Set: ";
    for (int x : st) cout << x << " ";
    cout << endl;

    unordered_map<string, int> um;
    um["apple"] = 3;
    um["banana"] = 5;
    cout << "unordered_map apple = " << um["apple"] << endl;

    map<string, int> grades;
    grades["Ali"] = 85;
    grades["Sara"] = 42;
    grades["Hina"] = 67;
    grades["Usman"] = 35;
    grades["Zara"] = 90;

    cout << "\nAll students:" << endl;
    for (auto& entry : grades)
        cout << entry.first << ": " << entry.second << endl;

    cout << "\nPassing students (>= 50):" << endl;
    for (auto& entry : grades) {
        if (entry.second >= 50)
            cout << entry.first << " (" << entry.second << ")" << endl;
    }

    return 0;
}