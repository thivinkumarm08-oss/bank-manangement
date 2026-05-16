#include <iostream>
#include <fstream>
#include <cstring>

using namespace std;

class BankAccount
{
private:
    int accountNumber;
    char name[50];
    float balance;

public:
    void createAccount()
    {
        cout << "Enter Account Number : ";
        cin >> accountNumber;

        cin.ignore();

        cout << "Enter Customer Name : ";
        cin.getline(name, 50);

        cout << "Enter Initial Balance : ";
        cin >> balance;
    }

    void displayAccount()
    {
        cout << "\nAccount Number : " << accountNumber;
        cout << "\nCustomer Name  : " << name;
        cout << "\nBalance        : " << balance << endl;
    }

    int getAccountNumber()
    {
        return accountNumber;
    }

    void deposit(float amount)
    {
        balance += amount;
        cout << "\nAmount Deposited Successfully!";
    }

    void withdraw(float amount)
    {
        if(amount <= balance)
        {
            balance -= amount;
            cout << "\nWithdrawal Successful!";
        }
        else
        {
            cout << "\nInsufficient Balance!";
        }
    }

    void showBalance()
    {
        cout << "\nCurrent Balance : " << balance << endl;
    }
};

void writeAccount()
{
    BankAccount acc;

    ofstream outFile("bank.dat", ios::binary | ios::app);

    acc.createAccount();

    outFile.write(reinterpret_cast<char*>(&acc), sizeof(acc));

    outFile.close();

    cout << "\nAccount Created Successfully!\n";
}

void displayAllAccounts()
{
    BankAccount acc;

    ifstream inFile("bank.dat", ios::binary);

    if(!inFile)
    {
        cout << "\nFile Not Found!";
        return;
    }

    while(inFile.read(reinterpret_cast<char*>(&acc), sizeof(acc)))
    {
        acc.displayAccount();
        cout << "\n---------------------------";
    }

    inFile.close();
}

void searchAccount()
{
    BankAccount acc;
    int accNo;
    bool found = false;

    ifstream inFile("bank.dat", ios::binary);

    cout << "\nEnter Account Number : ";
    cin >> accNo;

    while(inFile.read(reinterpret_cast<char*>(&acc), sizeof(acc)))
    {
        if(acc.getAccountNumber() == accNo)
        {
            acc.displayAccount();
            found = true;
            break;
        }
    }

    inFile.close();

    if(!found)
    {
        cout << "\nAccount Not Found!";
    }
}

int main()
{
    int choice;

    do
    {
        cout << "\n===================================";
        cout << "\n      BANK MANAGEMENT SYSTEM";
        cout << "\n===================================";
        cout << "\n1. Create Account";
        cout << "\n2. Display All Accounts";
        cout << "\n3. Search Account";
        cout << "\n4. Exit";
        cout << "\nEnter Your Choice : ";
        cin >> choice;

        switch(choice)
        {
        case 1:
            writeAccount();
            break;

        case 2:
            displayAllAccounts();
            break;

        case 3:
            searchAccount();
            break;

        case 4:
            cout << "\nThank You!";
            break;

        default:
            cout << "\nInvalid Choice!";
        }

    } while(choice != 4);

    return 0;
}