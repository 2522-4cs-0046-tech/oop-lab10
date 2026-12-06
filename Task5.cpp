#include<iostream>
#include<string>

using namespace std;

// ================= MODEL =================

class Item {
protected:
    int id;
    string title;
    bool borrowed;

public:
    Item(int i, string t) {
        id = i;
        title = t;
        borrowed = false;
    }

    virtual ~Item() {}

    int getId() const { return id; }
    string getTitle() const { return title; }
    bool isBorrowed() const { return borrowed; }

    bool borrow() {
        if (borrowed) {
            return false;
        }
        borrowed = true;
        return true;
    }

    bool giveBack() {
        if (!borrowed) {
            return false;
        }
        borrowed = false;
        return true;
    }

    virtual string type() const = 0;
    virtual int loanDays() const = 0;
    virtual string details() const = 0;

    friend ostream& operator<<(ostream& out, const Item& item) {
        out << "[" << item.id << "] "
            << item.type() << ": "
            << item.title << " "
            << item.details() << " - "
            << (item.borrowed ? "Borrowed" : "Available");
        return out;
    }
};

class Book : public Item {
private:
    string author;

public:
    Book(int i, string t, string a) : Item(i, t) {
        author = a;
    }

    string type() const override {
        return "Book";
    }

    int loanDays() const override {
        return 14;
    }

    string details() const override {
        return "by " + author;
    }
};

class DVD : public Item {
private:
    int minutes;

public:
    DVD(int i, string t, int m) : Item(i, t) {
        minutes = m;
    }

    string type() const override {
        return "DVD";
    }

    int loanDays() const override {
        return 3;
    }

    string details() const override {
        return "(" + to_string(minutes) + " min)";
    }
};

class Library {
private:
    Item* items[20];
    int count;
    int nextId;

public:
    Library() {
        count = 0;
        nextId = 1;
        for (int i = 0; i < 20; i++) {
            items[i] = nullptr;
        }
    }

    ~Library() {
        for (int i = 0; i < count; i++) {
            delete items[i];
            items[i] = nullptr;
        }
    }

    int addBook(string title, string author) {
        if (count >= 20) {
            return -1;
        }
        int assignedId = nextId++;
        items[count++] = new Book(assignedId, title, author);
        return assignedId;
    }

    int addDVD(string title, int minutes) {
        if (count >= 20) {
            return -1;
        }
        int assignedId = nextId++;
        items[count++] = new DVD(assignedId, title, minutes);
        return assignedId;
    }

    Item* findById(int id) {
        for (int i = 0; i < count; i++) {
            if (items[i] != nullptr && items[i]->getId() == id) {
                return items[i];
            }
        }
        return nullptr;
    }

    bool borrowItem(int id) {
        Item* found = findById(id);
        if (found == nullptr) {
            return false;
        }
        return found->borrow();
    }

    bool returnItem(int id) {
        Item* found = findById(id);
        if (found == nullptr) {
            return false;
        }
        return found->giveBack();
    }

    int size() const { return count; }
    const Item& getItem(int i) const { return *items[i]; }
};

// ================= VIEW =================

class LibraryView {
public:
    void showMenu() const {
        cout << "1.Add book 2.Add DVD 3.Show all 4.Borrow 5.Return 0.Exit\n";
    }

    string askText(const string& prompt) const {
        string value;
        cout << prompt;
        getline(cin >> ws, value);
        return value;
    }

    int askNumber(const string& prompt) const {
        int value;
        cout << prompt;
        cin >> value;
        return value;
    }

    void showAll(const Library& lib) const {
        if (lib.size() == 0) {
            cout << "Library is empty\n";
            return;
        }
        for (int i = 0; i < lib.size(); i++) {
            cout << lib.getItem(i) << "\n";
        }
    }

    void showSuccess(const string& msg) const {
        cout << "[OK] " << msg << "\n";
    }

    void showError(const string& msg) const {
        cout << "[!] " << msg << "\n";
    }
};

// ================= CONTROLLER =================

class LibraryController {
private:
    Library& library;
    LibraryView& view;

    void addBook() {
        string title = view.askText("Title: ");
        string author = view.askText("Author: ");
        int id = library.addBook(title, author);
        if (id == -1) {
            view.showError("Library is full");
        } else {
            view.showSuccess("Book added with id " + to_string(id));
        }
    }

    void addDVD() {
        string title = view.askText("Title: ");
        int minutes = view.askNumber("Minutes: ");
        int id = library.addDVD(title, minutes);
        if (id == -1) {
            view.showError("Library is full");
        } else {
            view.showSuccess("DVD added with id " + to_string(id));
        }
    }

    void borrow() {
        int id = view.askNumber("Item id: ");
        Item* item = library.findById(id);
        if (item == nullptr) {
            view.showError("No item with id " + to_string(id));
            return;
        }
        if (library.borrowItem(id)) {
            view.showSuccess("Borrowed " + item->getTitle() + ". Return within " + to_string(item->loanDays()) + " days");
        } else {
            view.showError(item->getTitle() + " is already borrowed");
        }
    }

    void giveBack() {
        int id = view.askNumber("Item id: ");
        Item* item = library.findById(id);
        if (item == nullptr) {
            view.showError("No item with id " + to_string(id));
            return;
        }
        if (library.returnItem(id)) {
            view.showSuccess("Returned " + item->getTitle());
        } else {
            view.showError(item->getTitle() + " was not borrowed");
        }
    }

public:
    LibraryController(Library& lib, LibraryView& v)
        : library(lib), view(v) {}

    void run() {
        while (true) {
            view.showMenu();
            int choice = view.askNumber("Choice: ");
            if (choice == 0) {
                view.showSuccess("Goodbye");
                break;
            } else if (choice == 1) {
                addBook();
            } else if (choice == 2) {
                addDVD();
            } else if (choice == 3) {
                view.showAll(library);
            } else if (choice == 4) {
                borrow();
            } else if (choice == 5) {
                giveBack();
            } else {
                view.showError("Invalid choice");
            }
        }
    }
};

// ================= MAIN =================

int main() {
    Library library;
    LibraryView view;
    LibraryController controller(library, view);
    controller.run();
    return 0;
}