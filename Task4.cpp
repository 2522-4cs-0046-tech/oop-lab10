#include<iostream>
#include<string>

using namespace std;

class Item {
private:
    string name;
    int price;
    int qty;

public:
    Item() : name(""), price(0), qty(0) {}

    Item(const string& itemName, int itemPrice, int itemQty)
        : name(itemName), price(itemPrice), qty(itemQty) {}

    int subtotal() const {
        return price * qty;
    }

    int getQty() const {
        return qty;
    }

    void addQty(int extra) {
        if (extra > 0) {
            qty += extra;
        }
    }

    bool operator==(const Item& other) const {
        return name == other.name;
    }

    friend ostream& operator<<(ostream& os, const Item& item) {
        os << item.name << " x" << item.qty << " = Rs. " << item.subtotal();
        return os;
    }
};

class Catalog {
private:
    string names[4];
    int prices[4];

public:
    Catalog() {
        names[0] = "Milk";
        prices[0] = 220;
        names[1] = "Bread";
        prices[1] = 150;
        names[2] = "Eggs";
        prices[2] = 30;
        names[3] = "Rice";
        prices[3] = 280;
    }

    int size() const {
        return 4;
    }

    bool isValid(int number) const {
        return number >= 1 && number <= 4;
    }

    Item makeItem(int number, int qty) const {
        if (!isValid(number) || qty <= 0) {
            return Item();
        }
        int idx = number - 1;
        return Item(names[idx], prices[idx], qty);
    }

    void getNames(string outNames[], int n) const {
        int limit = (n < 4) ? n : 4;
        for (int i = 0; i < limit; i++) {
            outNames[i] = names[i];
        }
    }
};

class Bill {
private:
    Item items[20];
    int count;

public:
    Bill() : count(0) {}

    Bill& operator+=(const Item& item) {
        for (int i = 0; i < count; i++) {
            if (items[i] == item) {
                items[i].addQty(item.getQty());
                return *this;
            }
        }
        if (count < 20) {
            items[count] = item;
            count++;
        }
        return *this;
    }

    int total() const {
        int sum = 0;
        for (int i = 0; i < count; i++) {
            sum += items[i].subtotal();
        }
        return sum;
    }

    const Item* getItems() const {
        return items;
    }

    int size() const {
        return count;
    }
};

class BillView {
public:
    template <typename T>
    void showList(const string& heading, const T list[], int n) const {
        cout << heading << "\n";
        for (int i = 0; i < n; i++) {
            cout << (i + 1) << ". " << list[i] << "\n";
        }
    }

    int askProduct() const {
        int choice;
        cout << "Product number (0 = finish): ";
        cin >> choice;
        return choice;
    }

    int askQty() const {
        int qty;
        cout << "Quantity: ";
        cin >> qty;
        return qty;
    }

    void showTotal(int totalAmount) const {
        cout << "TOTAL: Rs. " << totalAmount << "\n";
    }

    void showMessage(const string& msg) const {
        cout << msg << "\n";
    }
};

class BillController {
private:
    Catalog& catalog;
    Bill& bill;
    BillView& view;

public:
    BillController(Catalog& c, Bill& b, BillView& v)
        : catalog(c), bill(b), view(v) {}

    void run() {
        string productNames[4];
        catalog.getNames(productNames, 4);
        view.showList<string>("Products:", productNames, catalog.size());

        while (true) {
            int choice = view.askProduct();
            if (choice == 0) {
                break;
            }
            if (!catalog.isValid(choice)) {
                view.showMessage("No such product");
                continue;
            }
            int qty = view.askQty();
            if (qty <= 0) {
                view.showMessage("Invalid quantity");
                continue;
            }
            Item item = catalog.makeItem(choice, qty);
            bill += item;
        }

        view.showList<Item>("Your bill:", bill.getItems(), bill.size());
        view.showTotal(bill.total());
    }
};

int main() {
    Catalog catalog;
    Bill bill;
    BillView view;
    BillController controller(catalog, bill, view);
    controller.run();
    return 0;
}