#include <iostream>
#include <fstream>
#include <string>

using namespace std;

class UserProfile {
private:
    int entryID;
    string passcode;
    string username;
    double walletBalance;

public:
    void setValues(int id, string user, string pin, double balance) {
        entryID = id;
        username = user;
        passcode = pin;
        walletBalance = balance;
    }

    int getEntryID() {
        return entryID;
    }

    string getUsername() {
        return username;
    }

    string getPasscode() {
        return passcode;
    }

    double getWalletBalance() {
        return walletBalance;
    }

    void setWalletBalance(double value) {
        walletBalance = value;
    }

    void setPasscode(string newPin) {
        passcode = newPin;
    }

    void showAccountInfo() const {
        cout << "Account Name : " << username << endl;
        cout << "Balance      : " << walletBalance << endl;
    }
};

class TransactionManager {
private:
    int searchUser(UserProfile list[], int total, string accountName) {
        for (int i = 0; i < total; i++) {
            if (list[i].getUsername() == accountName) {
                return i;
            }
        }
        return -1;
    }

public:
    bool verifyAccess(UserProfile list[], int total, string user, string pin) {
        int foundIndex = searchUser(list, total, user);

        if (foundIndex != -1) {
            if (list[foundIndex].getPasscode() == pin) {
                cout << "\nLogin Successful!" << endl;
                return true;
            }
        }

        cout << "Login Failed!" << endl;
        return false;
    }

    void inquiry(UserProfile list[], int total, string user) {
        int foundIndex = searchUser(list, total, user);

        if (foundIndex >= 0) {
            cout << "\n--- Balance Inquiry ---" << endl;
            list[foundIndex].showAccountInfo();
        }
    }

    void processDeposit(UserProfile list[], int total, string user) {
        int foundIndex = searchUser(list, total, user);

        if (foundIndex >= 0) {
            double amount;

            cout << "Enter the Deposit Amount: ";
            cin >> amount;

            double updatedBalance = list[foundIndex].getWalletBalance() + amount;

            list[foundIndex].setWalletBalance(updatedBalance);

            cout << "Updated Balance: "
                 << list[foundIndex].getWalletBalance() << endl;
        }
    }

    void processDebit(UserProfile list[], int total, string user) {
        int foundIndex = searchUser(list, total, user);

        if (foundIndex >= 0) {
            double amount;

            cout << "Enter the Withdrawal Amount: ";
            cin >> amount;

            double currentBalance = list[foundIndex].getWalletBalance();

            if (amount <= currentBalance) {
                currentBalance = currentBalance - amount;

                list[foundIndex].setWalletBalance(currentBalance);

                cout << "Withdrawal Successful!" << endl;
                cout << "Remaining Balance: "
                     << list[foundIndex].getWalletBalance() << endl;
            }
            else {
                cout << "Declined. You do not have enough funds for this transaction." << endl;
            }
        }
    }

    void modifyCredentials(UserProfile list[], int total, string user) {
        int foundIndex = searchUser(list, total, user);

        if (foundIndex >= 0) {
            string newPin;

            cout << "Enter New PIN: ";
            cin >> newPin;

            list[foundIndex].setPasscode(newPin);

            cout << "PIN Changed Successfully!" << endl;
        }
    }
};

int main() {
    const int LIMIT = 10;

    UserProfile accounts[LIMIT];
    TransactionManager session;

    ifstream fileInput("Account.txt");

    if (!fileInput.is_open()) {
        cout << "The file could not open!" << endl;
        cout << "Verify that the source file is located in the root application folder." << endl;
        return 1;
    }

    int recordCount = 0;

    while (recordCount < LIMIT) {
        int id;
        string user;
        string pin;
        double balance;

        if (fileInput >> id >> user >> pin >> balance) {
            accounts[recordCount].setValues(id, user, pin, balance);
            recordCount++;
        }
        else {
            break;
        }
    }

    fileInput.close();

    if (recordCount == 0) {
        cout << "Initialization failed: Account registry is empty or corrupted." << endl;
        return 1;
    }

    string targetUser;
    string targetPin;

    cout << "Enter Account Name: ";
    cin >> targetUser;

    cout << "Enter PIN: ";
    cin >> targetPin;

    if (!session.verifyAccess(accounts, recordCount, targetUser, targetPin)) {
        return 0;
    }

    int navSelect;

    do {
        cout << "\n--- ATM MENU ---"
             << "\n1. Check Balance"
             << "\n2. Deposit"
             << "\n3. Withdraw"
             << "\n4. Change PIN"
             << "\n5. Exit"
             << "\nChoice: ";

        cin >> navSelect;

        if (navSelect == 1) {
            session.inquiry(accounts, recordCount, targetUser);
        }
        else if (navSelect == 2) {
            session.processDeposit(accounts, recordCount, targetUser);
        }
        else if (navSelect == 3) {
            session.processDebit(accounts, recordCount, targetUser);
        }
        else if (navSelect == 4) {
            session.modifyCredentials(accounts, recordCount, targetUser);
        }
        else if (navSelect == 5) {
            cout << "Exiting program. Thank you!" << endl;
        }
        else {
            cout << "Invalid Choice!" << endl;
        }

    } while (navSelect != 5);

    return 0;
}