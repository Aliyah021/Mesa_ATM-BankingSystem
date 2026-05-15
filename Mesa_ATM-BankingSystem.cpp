#include <iostream>
using namespace std;

class ATM {
public:
    int id;
    string AccName, Pin;
    double Balance;

    void displayAccount() {
        cout << "Account Name : " << AccName << endl;
        cout << "Balance      : " << Balance << endl;
    }

    void CheckBalance(ATM arr[], int size, string name) {
        for (int i = 0; i < size; i++) {
            if (arr[i].AccName == name) {
                cout << "--- Balance Inquiry ---" << endl;
                arr[i].displayAccount();
                return;
            }
        }
    }

    void Deposit(ATM arr[], int size, string name) {
        for (int i = 0; i < size; i++) {
            if (arr[i].AccName == name) {
                double amount;
                cout << "Enter Deposit Amount: ";
                cin >> amount;

                arr[i].Balance += amount;

                cout << "Updated Balance: " << arr[i].Balance << endl;
                return;
            }
        }
    }

    void Withdraw(ATM arr[], int size, string name) {
        for (int i = 0; i < size; i++) {
            if (arr[i].AccName == name) {
                double amount;

                cout << "Enter the Withdrawal Amount: ";
                cin >> amount;

                if (amount <= arr[i].Balance) {
                    arr[i].Balance -= amount;
                    cout << "Withdrawal Successful!" << endl;
                    cout << "Remaining Balance: " << arr[i].Balance << endl;
                } else {
                    cout << "Insufficient Funds!" << endl;
                }

                return;
            }
        }
    }

    void ChangePin(ATM arr[], int size, string name) {
        for (int i = 0; i < size; i++) {
            if (arr[i].AccName == name) {
                string newPin;

                cout << "Enter New PIN: ";
                cin >> newPin;

                arr[i].Pin = newPin;

                cout << "PIN Changed Successfully!" << endl;
                return;
            }
        }
    }

    bool Login(ATM arr[], int size, string name, string inputPin) {
        for (int i = 0; i < size; i++) {
            if (arr[i].AccName == name && arr[i].Pin == inputPin) {
                cout << "\nLogin Successful!" << endl;
                return true;
            }
        }

        cout << "Login Failed!" << endl;
        return false;
    }
};

int main() {
    ATM myatms[10];
    ATM helper;

    myatms[0] = {2001, "Ethan", "4412", 8500.25};
    myatms[1] = {2002, "Sloane", "9021", 12300.0};
    myatms[2] = {2003, "Caleb", "3344", 420.75};
    myatms[3] = {2004, "Maya", "1592", 6700.0};
    myatms[4] = {2005, "Julian", "8877", 25000.50};
    myatms[5] = {2006, "Ivy", "1001", 150.0};
    myatms[6] = {2007, "Roman", "5566", 9800.0};
    myatms[7] = {2008, "Hazel", "2468", 45000.0};
    myatms[8] = {2009, "Silas", "1357", 3100.20};
    myatms[9] = {2010, "Jade", "7788", 120.0};

    string name, pin;

    cout << "Enter Account Name: ";
    cin >> name;

    cout << "Enter PIN: ";
    cin >> pin;

    bool success = helper.Login(myatms, 10, name, pin);

    if (!success) {
        return 0;
    }

    int choice;

    cout << "\n1. Check Balance";
    cout << "\n2. Deposit";
    cout << "\n3. Withdraw";
    cout << "\n4. Change PIN";

    cout << "\nChoice: ";
    cin >> choice;

    if (choice == 1) {
        helper.CheckBalance(myatms, 10, name);
    }
    else if (choice == 2) {
        helper.Deposit(myatms, 10, name);
    }
    else if (choice == 3) {
        helper.Withdraw(myatms, 10, name);
    }
    else if (choice == 4) {
        helper.ChangePin(myatms, 10, name);
    }
    else {
        cout << "Invalid Choice!" << endl;
    }

    return 0;
}