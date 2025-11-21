#include <iostream>
#include <thread>
#include <chrono>
#include <cstdlib>
#include <ctime>
using namespace std;

struct Transaction {
    string type;
    
    double amount;
    string dateTime;
};

class ATM {
private:
    double balance;
    int pin;
    int lang;
    Transaction history[10]; // store last 10 transactions
    int transCount;          // number of transactions stored

public:
    ATM(double initialBalance, int userPin, int language) {
        balance = initialBalance;
        pin = userPin;
        lang = language;
        transCount = 0;
    }

    string getCurrentDateTime() {
        time_t now = time(0);
        char* dt = ctime(&now);
        string dateStr(dt);
        dateStr.pop_back(); // remove newline
        return dateStr;
    }

    void addTransaction(string type, double amount) {
        if (transCount < 10) {
            history[transCount++] = { type, amount, getCurrentDateTime() };
        } else {
            // Shift left and add new at the end
            for (int i = 1; i < 10; i++) {
                history[i - 1] = history[i];
            }
            history[9] = { type, amount, getCurrentDateTime() };
        }
    }

    bool verifyPin() {
        int enteredPin;
        if (lang == 1)
            cout << "Enter PIN: ";
        else
            cout << "PIN ???? ????: ";
        cin >> enteredPin;
        if (enteredPin == pin) {
            return true;
        } else {
            if (lang == 1)
                cout << "Incorrect PIN!" << endl;
            else
                cout << "??? PIN!" << endl;
            return false;
        }
    }

    void viewBalance() {
        if (lang == 1)
            cout << "Your Balance: Rs. " << balance << endl;
        else
            cout << "???? ??????: Rs. " << balance << endl;
    }

    void withdraw(double amount) {
        if (amount <= balance) {
            if (lang == 1)
                cout << "Processing withdrawal..." << endl;
            else
                cout << "?????? ????????? ?? ??? ??..." << endl;

            this_thread::sleep_for(chrono::seconds(3));
            balance -= amount;

            addTransaction((lang == 1) ? "Withdraw" : "??????", amount);

            if (lang == 1) {
                cout << "Please collect your cash." << endl;
                cout << "Remaining Balance: Rs. " << balance << endl;
            } else {
                cout << "????? ???? ??? ????" << endl;
                cout << "??? ??????: Rs. " << balance << endl;
            }
        } else {
            if (lang == 1)
                cout << "Insufficient balance!" << endl;
            else
                cout << "???????? ?????? ????!" << endl;
        }
    }

    void deposit(double amount) {
        balance += amount;
        addTransaction((lang == 1) ? "Deposit" : "???", amount);

        if (lang == 1) {
            cout << "Amount deposited successfully." << endl;
            cout << "New Balance: Rs. " << balance << endl;
        } else {
            cout << "???? ??????????? ??? ????" << endl;
            cout << "??? ??????: Rs. " << balance << endl;
        }
    }

    void viewStatement() {
        if (transCount == 0) {
            if (lang == 1)
                cout << "No transactions yet." << endl;
            else
                cout << "??? ?? ??? ???-??? ?????" << endl;
            return;
        }

        if (lang == 1)
            cout << "===== Transaction History =====\n";
        else
            cout << "===== ???-??? ?????? =====\n";

        for (int i = 0; i < transCount; i++) {
            cout << i + 1 << ". " << history[i].type
                 << " - Rs. " << history[i].amount
                 << " on " << history[i].dateTime << endl;
        }
    }

    int getLanguage() {
        return lang;
    }
};

int main() {
    int langChoice;
    cout << "Select Language / ???? ?????:\n1. English\n2. ??????\nChoice: ";
    cin >> langChoice;

    int setPin;
    if (langChoice == 1)
        cout << "Set your 4-digit PIN: ";
    else
        cout << "???? 4 ????? ?? PIN ??? ????: ";
    cin >> setPin;

    system("cls");
    if (langChoice == 1)
        cout << "Enter your PIN to access ATM: ";
    else
        cout << "ATM ?????? ???? ?? ??? PIN ???? ????: ";
    int enteredPin;
    cin >> enteredPin;

    if (enteredPin != setPin) {
        if (langChoice == 1)
            cout << "Incorrect PIN! Access denied.\n";
        else
            cout << "??? PIN! ?????? ?????????\n";
        return 0;
    }

    ATM atm(10000, setPin, langChoice);
    int choice;
    double amount;
    char op;

    do {
        system("cls");
        if (langChoice == 1) {
            cout << "===== ATM MENU =====" << endl;
            cout << "1. View Balance" << endl;
            cout << "2. Cash Withdraw" << endl;
            cout << "3. Cash Deposit" << endl;
            cout << "4. View Statement" << endl;
            cout << "5. Exit" << endl;
            cout << "Enter Your Choice: ";
        } else {
            cout << "===== ????? ?????? =====" << endl;
            cout << "1. ?????? ?????" << endl;
            cout << "2. ??? ??????" << endl;
            cout << "3. ??? ???" << endl;
            cout << "4. ????? ?????" << endl;
            cout << "5. ???? ??????" << endl;
            cout << "???? ?????? ???? ????: ";
        }
        cin >> choice;

        switch (choice) {
        case 1:
            if (atm.verifyPin())
                atm.viewBalance();
            break;

        case 2:
            if (atm.verifyPin()) {
                if (langChoice == 1)
                    cout << "Enter amount to withdraw: ";
                else
                    cout << "?????? ?? ??? ???? ???? ????: ";
                cin >> amount;
                atm.withdraw(amount);
            }
            break;

        case 3:
            if (atm.verifyPin()) {
                if (langChoice == 1)
                    cout << "Enter amount to deposit: ";
                else
                    cout << "??? ???? ?? ??? ???? ???? ????: ";
                cin >> amount;
                atm.deposit(amount);
            }
            break;

        case 4:
            if (atm.verifyPin())
                atm.viewStatement();
            break;

        case 5:
            if (langChoice == 1)
                cout << "Thanks for using ATM!" << endl;
            else
                cout << "ATM ?? ????? ???? ?? ??? ???????!" << endl;
            break;

        default:
            if (langChoice == 1)
                cout << "Invalid choice!" << endl;
            else
                cout << "?????? ??????!" << endl;
        }

        if (choice != 5) {
            if (langChoice == 1)
                cout << "\nDo You Want to Try Another Transaction [y/n]: ";
            else
                cout << "\n???? ?? ?? ?? ???-??? ???? ????? ???? [y/n]: ";
            cin >> op;
        } else {
            op = 'n';
        }

    } while (op == 'y' || op == 'Y');

    return 0;
}
