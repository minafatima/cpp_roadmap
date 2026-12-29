#include <iostream>
#include <string>
#include <vector>
using namespace std;


class Professor {
private:
    string name;
public:
    Professor(string n) : name(n) {}
    string getName() { return name; }
    ~Professor() { cout << "Professor " << name << " destroyed" << endl; }
};

class University {
private:
    string name;
    vector<Professor*> professors;   
public:
    University(string n) : name(n) {}
    void addProfessor(Professor* p) { professors.push_back(p); }
    void showProfessors() {
        cout << name << " professors:" << endl;
        for (Professor* p : professors)
            cout << " - " << p->getName() << endl;
    }
    ~University() { cout << "University " << name << " closed" << endl; }
};

class Room {
private:
    string name;
public:
    Room(string n) : name(n) { cout << "Room " << name << " created" << endl; }
    string getName() { return name; }
    ~Room() { cout << "Room " << name << " destroyed" << endl; }
};

class House {
private:
    vector<Room> rooms;            
public:
    House() {
        rooms.reserve(3);
        rooms.emplace_back("Bedroom");
        rooms.emplace_back("Kitchen");
        rooms.emplace_back("Lounge");
    }
    void showRooms() {
        cout << "House rooms:" << endl;
        for (Room& r : rooms)
            cout << " - " << r.getName() << endl;
    }
};

int main() {
    
    Professor p1("Dr. Ahmed");
    Professor p2("Dr. Sara");
    {
        University uni("UOS");
        uni.addProfessor(&p1);
        uni.addProfessor(&p2);
        uni.showProfessors();
    }  
    cout << p1.getName() << " still exists after the university closed" << endl;

    
    {
        House h;
        h.showRooms();
    } 

    return 0;
}