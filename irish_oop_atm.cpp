 #include <iostream>
#include <fstream>
#include <vector>

using namespace std;

class BankUser
{
private:

    int id;
    string name;
    string pin;
    double balance;

public:

    BankUser(int i, string n, string p, double b)
    {
        id = i;
        name = n;
        pin = p;
        balance = b;
    }

    string getName()
    {
        return name;
    }

    string getPin()
    {
        return pin;
    }

    double getBalance()
    {
        return balance;
    }

    void showBalance()
    {
        cout << "\nCurrent Balance: " << balance << endl;
    }

    void deposit(double amount)
    {
        balance += amount;

        cout << "Deposit successful.\n";
    }

    void withdraw(double amount)
    {
        if(amount > balance)
        {
            cout << "Insufficient balance.\n";
        }
        else
        {
            balance -= amount;

            cout << "Withdrawal successful.\n";
        }
    }

    void changePin(string newPin)
    {
        pin = newPin;

        cout << "PIN changed successfully.\n";
    }

    void save(ofstream &file)
    {
        file << id << " "
             << name << " "
             << pin << " "
             << balance << endl;
    }
};

int main()
{
    // CREATE DATABASE FILE AUTOMATICALLY

    ofstream createFile("accounts.txt");

    createFile << "1 irish 2006 1000\n";
    createFile << "2 maria 1234 5000\n";
    createFile << "3 kevin 1111 3000\n";
    createFile << "4 john 4321 7000\n";
    createFile << "5 anne 2222 4500\n";
    createFile << "6 mark 6789 2500\n";
    createFile << "7 jessa 9999 8000\n";
    createFile << "8 carlo 1357 6000\n";
    createFile << "9 nina 2468 3500\n";
    createFile << "10 paul 5555 9000\n";

    createFile.close();

    vector<BankUser> users;

    ifstream readFile("accounts.txt");

    int accId;
    string accName;
    string accPin;
    double accBalance;

    while(readFile >> accId >> accName >> accPin >> accBalance)
    {
        users.push_back(
            BankUser(accId, accName, accPin, accBalance)
        );
    }

    readFile.close();

    string loginName;
    string loginPin;

    cout << "========== ATM SYSTEM ==========\n";

    cout << "Enter Account Name: ";
    cin >> loginName;

    cout << "Enter PIN: ";
    cin >> loginPin;

    int currentUser = -1;

    for(int i = 0; i < users.size(); i++)
    {
        if(users[i].getName() == loginName &&
           users[i].getPin() == loginPin)
        {
            currentUser = i;
            break;
        }
    }

    if(currentUser == -1)
    {
        cout << "\nInvalid account name or PIN.\n";

        return 0;
    }

    cout << "\nLogin Successful!\n";

    int choice;
    double amount;
    string newPin;

    do
    {
        cout << "\n========== MENU ==========\n";
        cout << "1. Check Balance\n";
        cout << "2. Deposit\n";
        cout << "3. Withdraw\n";
        cout << "4. Change PIN\n";
        cout << "5. Exit\n";

        cout << "Enter choice: ";
        cin >> choice;

        switch(choice)
        {
            case 1:

                users[currentUser].showBalance();

                break;

            case 2:

                cout << "Enter amount: ";
                cin >> amount;

                if(amount > 0)
                {
                    users[currentUser].deposit(amount);
                }
                else
                {
                    cout << "Invalid amount.\n";
                }

                break;

            case 3:

                cout << "Enter amount: ";
                cin >> amount;

                if(amount > 0)
                {
                    users[currentUser].withdraw(amount);
                }
                else
                {
                    cout << "Invalid amount.\n";
                }

                break;

            case 4:

                cout << "Enter new PIN: ";
                cin >> newPin;

                users[currentUser].changePin(newPin);

                break;

            case 5:

                cout << "\nThank you for using the ATM.\n";

                break;

            default:

                cout << "Invalid choice.\n";
        }

    }
    while(choice != 5);

    // SAVE UPDATED DATA

    ofstream saveFile("accounts.txt");

    for(int i = 0; i < users.size(); i++)
    {
        users[i].save(saveFile);
    }

    saveFile.close();

    return 0;
}