#include <iostream>
#include <string>
using namespace std;

template <typename T>
T maxOf(T a, T b) {
    return (a > b) ? a : b;
}
template <typename T>
class Box {
private:
    T first, second;
public:
    Box(T a, T b) : first(a), second(b) {}
    T larger() { return (first > second) ? first : second; }
    bool areEqual() { return first == second; }
    void show() { cout << "Items: " << first << " and " << second << endl; }
};

template <typename K, typename V>
class Pair {
private:
    K key;
    V value;
public:
    Pair(K k, V v) : key(k), value(v) {}
    void show() { cout << key << " -> " << value << endl; }
};
template <typename T>
void describe(T v) {
    cout << "Value: " << v << endl;
}

template <>
void describe<bool>(bool v) {
    cout << "Boolean: " << (v ? "true" : "false") << endl;
}

int main() {
    Box<int> b1(10, 20);
    b1.show();
    cout << "Larger: " << b1.larger() << endl;
    cout << "Equal? " << (b1.areEqual() ? "Yes" : "No") << endl;

    Box<double> b2(3.5, 2.1);
    b2.show();
    cout << "Larger: " << b2.larger() << endl;

    Box<string> b3("apple", "banana");
    b3.show();
    cout << "Larger: " << b3.larger() << endl;

    cout << "maxOf(7, 3) = " << maxOf(7, 3) << endl;
    cout << "maxOf(2.5, 9.1) = " << maxOf(2.5, 9.1) << endl;

    Pair<string, int> p("Age", 20);
    p.show();

    describe(42);
    describe(true);
    return 0;
}