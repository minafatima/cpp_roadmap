#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
using namespace std;

class Employee {
public:
    string name;
    double salary;
    Employee(string n, double s) : name(n), salary(s) {}
};

int main() {
    vector<Employee> staff = {
        Employee("Ali", 50000),
        Employee("Sara", 75000),
        Employee("Hina", 62000),
        Employee("Usman", 48000),
        Employee("Zara", 90000)
    };

    cout << "Original list:" << endl;
    for (vector<Employee>::iterator it = staff.begin(); it != staff.end(); ++it)
        cout << it->name << ": " << it->salary << endl;

    sort(staff.begin(), staff.end(),
         [](const Employee& a, const Employee& b) {
             return a.salary < b.salary;   
         });

    cout << "\nSorted by salary (low to high):" << endl;
    for (const Employee& e : staff)
        cout << e.name << ": " << e.salary << endl;

    auto found = find_if(staff.begin(), staff.end(),
                         [](const Employee& e) { return e.salary > 70000; });
    if (found != staff.end())
        cout << "\nFirst employee above 70000: " << found->name << endl;

    int count = count_if(staff.begin(), staff.end(),
                         [](const Employee& e) { return e.salary >= 60000; });
    cout << "Employees earning 60000 or more: " << count << endl;

    for_each(staff.begin(), staff.end(),
             [](Employee& e) { e.salary *= 1.10; });

    cout << "\nAfter 10% raise:" << endl;
    for (const Employee& e : staff)
        cout << e.name << ": " << e.salary << endl;

    return 0;
}
