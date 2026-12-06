#include<iostream>
#include<string>

using namespace std;

// Model
class BankAccount {
private:
    string owner;
    double balance;

public:
    BankAccount(string str, double bal) {
        owner = str;
        balance = bal;
    }

    bool deposit(double amount) {
        if (amount <= 0) {
            return false;
        }
        balance += amount;
        return true;
    }

    bool withdraw(double amount) {
        if (amount <= 0 || amount > balance) {
            return false;
        }
        balance -= amount;
        return true;
    }

    string getOwner() {
        return owner;
    }

    double getBalance() {
        return balance;
    }
};

// View
class AccountView {
public:
    int showMenu() {
        int choice = 0;

        cout << "\n Bank Account Menu \n";
        cout << "1.Deposit\n";
        cout << "2.Withdraw\n";
        cout << "3.Show Balance\n";
        cout << "4.Exit\n";
        cout << "Enter Choice: ";
        cin >> choice;
        return choice;
    }

    double askAmount() {
        double amount = 0;
        cout << "Enter amount: ";
        cin >> amount;
        return amount;
    }

    void showBalance(string owner, double balance) {
        cout << "Owner: " << owner << "\n";
        cout << "Balance: " << balance << "\n";
    }

    void showMessage(string msg) {
        cout << msg << "\n";
    }
};

// Account Controller
class AccountController {
private:
    BankAccount& model;
    AccountView& view;

public:
    AccountController(BankAccount& m, AccountView& v) : model(m), view(v) {}

    void output() {
        int choice = 0;

        while (choice != 4) {
            choice = view.showMenu();

            if (choice == 1) {
                double amount = view.askAmount();
                if (model.deposit(amount)) {
                    view.showMessage("Deposit successful");
                } else {
                    view.showMessage("Invalid amount");
                }
            }
            else if (choice == 2) {
                double amount = view.askAmount();
                if (model.withdraw(amount)) {
                    view.showMessage("Withdraw successful");
                } else {
                    view.showMessage("Insufficient balance or invalid amount");
                }
            }
            else if (choice == 3) {
                view.showBalance(model.getOwner(), model.getBalance());
            }
            else if (choice == 4) {
                view.showMessage("Exiting...");
            }
            else {
                view.showMessage("Invalid choice");
            }
        }
    }
};

int main() {
    BankAccount account("Ali", 1000);
    AccountView view;
    AccountController controller(account, view);

    controller.output();

    return 0;
}