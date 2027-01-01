#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
using namespace std;

class Item {
protected:
    int id;
    string title;
    bool available;
public:
    Item(int i, string t) : id(i), title(t), available(true) {}
    virtual ~Item() {}
    virtual void display() const = 0;
    int getId() const { return id; }
    string getTitle() const { return title; }
    bool isAvailable() const { return available; }
    void setAvailable(bool a) { available = a; }
};

class Book : public Item {
    string author;
public:
    Book(int i, string t, string a) : Item(i, t), author(a) {}
    void display() const override {
        cout << "[Book] #" << id << " " << title << " by " << author
             << (available ? " (available)" : " (borrowed)") << endl;
    }
};

class Magazine : public Item {
    int issue;
public:
    Magazine(int i, string t, int is) : Item(i, t), issue(is) {}
    void display() const override {
        cout << "[Magazine] #" << id << " " << title << ", issue " << issue
             << (available ? " (available)" : " (borrowed)") << endl;
    }
};

class Member {
    string name;
    vector<Item*> borrowed;
public:
    Member(string n) : name(n) {}
    string getName() const { return name; }

    void borrow(Item* item) {
        if (item->isAvailable()) {
            item->setAvailable(false);
            borrowed.push_back(item);
            cout << name << " borrowed: " << item->getTitle() << endl;
        } else {
            cout << name << " could not borrow: " << item->getTitle()
                 << " (already borrowed)" << endl;
        }
    }

    void giveBack(Item* item) {
        auto it = find(borrowed.begin(), borrowed.end(), item);
        if (it != borrowed.end()) {
            item->setAvailable(true);
            borrowed.erase(it);
            cout << name << " returned: " << item->getTitle() << endl;
        } else {
            cout << name << " does not have: " << item->getTitle() << endl;
        }
    }
};

template <typename T, typename Pred>
T* findFirst(vector<T*>& v, Pred p) {
    auto it = find_if(v.begin(), v.end(), [&](T* x) { return p(*x); });
    return (it == v.end()) ? nullptr : *it;
}

template <typename T, typename Pred>
int countMatching(const vector<T*>& v, Pred p) {
    return count_if(v.begin(), v.end(), [&](T* x) { return p(*x); });
}

class Library {
    string name;
    vector<Item*> items;
    vector<Member> members;
public:
    Library(string n) : name(n) {}
    Library(const Library&) = delete;
    Library& operator=(const Library&) = delete;

    ~Library() {
        for (Item* i : items) delete i;   
        cout << name << " closed, all items freed." << endl;
    }

    void addItem(Item* i) { items.push_back(i); }
    void addMember(const string& n) { members.emplace_back(n); }

    Item* findById(int id) {
        return findFirst(items, [id](const Item& i) { return i.getId() == id; });
    }

    Member* findMember(const string& n) {
        auto it = find_if(members.begin(), members.end(),
                          [&](const Member& m) { return m.getName() == n; });
        return (it == members.end()) ? nullptr : &(*it);
    }

    void showAll() const {
        for (const Item* i : items) i->display();
    }

    void sortByTitle() {
        sort(items.begin(), items.end(),
             [](Item* a, Item* b) { return a->getTitle() < b->getTitle(); });
    }

    int availableCount() const {
        return countMatching(items, [](const Item& i) { return i.isAvailable(); });
    }

    void checkout(const string& memberName, int itemId) {
        Member* m = findMember(memberName);
        Item* it = findById(itemId);
        if (!m || !it) { cout << "Member or item not found." << endl; return; }
        m->borrow(it);
    }

    void returnItem(const string& memberName, int itemId) {
        Member* m = findMember(memberName);
        Item* it = findById(itemId);
        if (!m || !it) { cout << "Member or item not found." << endl; return; }
        m->giveBack(it);
    }
};

int main() {
    Library lib("City Library");
    lib.addItem(new Book(1, "C++ Primer", "Lippman"));
    lib.addItem(new Book(2, "Clean Code", "Martin"));
    lib.addItem(new Magazine(3, "Tech Weekly", 42));
    lib.addItem(new Book(4, "Algorithms", "Sedgewick"));
    lib.addMember("Ali");
    lib.addMember("Sara");

    lib.showAll();
    lib.checkout("Ali", 1);
    lib.checkout("Sara", 1);  
    lib.checkout("Sara", 3);

    lib.sortByTitle();
    lib.showAll();
    cout << "\nAvailable items: " << lib.availableCount() << endl;

    lib.returnItem("Ali", 1);
    cout << "Available items: " << lib.availableCount() << endl;

    return 0;
}
