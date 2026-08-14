#include <bits/stdc++.h>
using namespace std;

struct Transaction
{
    string transaction_type;
    int amount;
};
class BankAccount
{
private:
    vector<Transaction> transactionHistory;
    long long Account_Number;
    string Holder_Name;
    int Balance;

public:
    BankAccount(long long an, string hn, int bal) : Account_Number(an),
                                                    Holder_Name(hn),
                                                    Balance(bal)
    {
        if (bal < 0)
        {
            throw invalid_argument("Enter a valid balance.");
        }

        if (hn == "")
        {
            throw invalid_argument("Holder name can't be empty.");
        }

        if (an <= 0)
        {
            throw invalid_argument("Account number must be positive.");
        }
    }

    virtual ~BankAccount() = default;

    void deposit(int val)
    {
        if (val <= 0)
        {
            cout << "Enter a valid amount to deposit." << endl;
            return;
        }

        cout << "The amount deposited is: " << val << endl;
        cout << "Previous balance was: " << Balance << endl;

        Balance += val;
        transactionHistory.push_back({"Deposit", val});
        cout << "The new updated balance is: "
             << Balance << endl;
    }

    virtual void withdraw(int val)
    {
        if (val <= 0)
        {
            cout << "Enter a valid value to withdraw." << endl;
            return;
        }

        if (val > Balance)
        {
            cout << "Not sufficient balance." << endl;
            return;
        }

        cout << "The amount withdrawn is: "
             << val << endl;

        cout << "Previous balance was: "
             << Balance << endl;

        Balance -= val;
        transactionHistory.push_back({"Withdraw", val});
        cout << "The new updated balance is: "
             << Balance << endl;
    }

    void checkBalance()
    {
        cout << "The current balance is: "
             << Balance << endl;
    }

    void displayDetails()
    {
        cout << "Account Number: "
             << Account_Number << endl;

        cout << "Holder Name: "
             << Holder_Name << endl;

        cout << "Balance: "
             << Balance << endl;
    }

    int getAccountNumber()
    {
        return Account_Number;
    }

    int getBalance()
    {
        return Balance;
    }

    void setHolderName(string name)
    {
        if (name == "")
        {
            throw invalid_argument(
                "Holder name can't be empty.");
        }

        Holder_Name = name;

        cout << "Holder Name successfully changed!" << endl;
        cout << "New Holder Name is: "
             << Holder_Name << endl;
    }

    void showTransactionHistory()
    {
        cout << "Trasaction History :" << endl;
        for (const Transaction &transaction : transactionHistory)
        {
            cout << transaction.transaction_type
                 << ":"
                 << transaction.amount
                 << endl;
        }
    }

protected:
    void updateBalance(int val)
    {
        Balance += val;
    }
    void addTransaction(string type, int val)
    {
        transactionHistory.push_back({type, val});
    }
};

// ------------------------------------ //

class Bank
{
private:
    unordered_map<int, unique_ptr<BankAccount>> accounts;

public:
    void addAccount(unique_ptr<BankAccount> acc)
    {

        if (!acc)
        {
            throw invalid_argument("Invalid account.");
        }

        int id = acc->getAccountNumber();

        if (accounts.find(id) != accounts.end())
        {
            throw invalid_argument(
                "Account already exists.");
        }

        cout << "Account created successfully!" << endl;

        accounts[id] = move(acc);
    }

    BankAccount &findAccount(int id)
    {

        if (accounts.find(id) != accounts.end())
        {
            return *accounts[id];
        }

        throw invalid_argument(
            "Account doesn't exist.");
    }

    void withdrawFromAccount(int id, int amount)
    {

        BankAccount &acc = findAccount(id);

        acc.withdraw(amount);
    }

    void depositToAccount(int id, int amount)
    {

        BankAccount &acc = findAccount(id);

        acc.deposit(amount);
    }

    void checkAccountBalance(int id)
    {

        BankAccount &acc = findAccount(id);

        acc.checkBalance();
    }

    void displayAccountDetails(int id)
    {

        BankAccount &acc = findAccount(id);

        acc.displayDetails();
    }

    void deleteAccount(int id)
    {

        if (accounts.find(id) != accounts.end())
        {
            accounts.erase(id);
            return;
        }

        throw invalid_argument(
            "Account number doesn't exist.");
    }

    void updateAccount(int id, string name)
    {

        if (name == "" || id <= 0)
        {
            throw invalid_argument(
                "Enter valid details!");
        }

        BankAccount &acc = findAccount(id);

        acc.setHolderName(name);
    }
    void showTransactionHistory(int id)
    {
        BankAccount &acc = findAccount(id);
        acc.showTransactionHistory();
    }
};

// ------------------------------------ //

class SavingsAccount : public BankAccount
{
private:
    double interest_rate;

public:
    SavingsAccount(
        long long an,
        string hn,
        int bal,
        double ir) : BankAccount(an, hn, bal),
                     interest_rate(ir)
    {
        if (ir < 0)
        {
            throw invalid_argument(
                "Enter valid interest value!");
        }
    }

    void calculateInterest()
    {

        int balance = getBalance();

        double interest =
            (balance * interest_rate) / 100;

        cout << "Interest to pay is: "
             << interest << endl;
    }

    void withdraw(int val) override
    {

        if (val <= 0)
        {
            throw invalid_argument(
                "Withdraw amount must be positive.");
        }

        int balance = getBalance();

        if (val <= balance - 1000)
        {

            BankAccount::withdraw(val);
        }
        else
        {

            throw invalid_argument(
                "Can't withdraw; minimum balance should be 1000.");
        }
    }
};

// ------------------------------------ //

class CurrentAccount : public BankAccount
{
private:
    double overdraft_limit;

public:
    CurrentAccount(
        long long an,
        string hn,
        int bal,
        double odl) : BankAccount(an, hn, bal),
                      overdraft_limit(odl)
    {
        if (overdraft_limit < 0)
        {
            throw invalid_argument(
                "Overdraft limit cannot be negative!");
        }
    }

    void withdraw(int val) override
    {

        if (val <= 0)
        {
            throw invalid_argument(
                "Withdraw amount must be positive.");
        }

        int balance = getBalance();

        if (val > (balance + overdraft_limit))
        {

            throw invalid_argument(
                "Not sufficient amount; higher than overdraft limit.");
        }

        else if (
            val > balance &&
            (val - balance) <= overdraft_limit)
        {

            updateBalance(-balance);

            int remaining = val - balance;

            overdraft_limit -= remaining;
            addTransaction("Withdraw", val);
            cout << "Overdraft limit used: "
                 << remaining << endl;

            cout << "Current overdraft limit: "
                 << overdraft_limit << endl;
        }

        else if (val <= balance)
        {

            BankAccount::withdraw(val);
        }
    }
};

// ------------------------------------ //

// long long generateAccountNumber() {
//     static random_device rd;
//     static mt19937 gen(rd());

//     uniform_int_distribution<long long> dist(100000, 999999);

//     return dist(gen);
// }
void getBasicAccountData(int &an, string &hn, int &bal)
{

    cout << "Enter Account Number: ";
    cin >> an;

    cout << "Enter Holder Name: ";
    cin >> hn;

    cout << "Enter Balance: ";
    cin >> bal;
}

int main()
{
    Bank bank;
    while (true)
    {
        try
        {

            cout << endl;
            cout << "================================" << endl;
            cout << "        BANKING SYSTEM" << endl;
            cout << "================================" << endl;

            cout << "1. Create Account" << endl;
            cout << "2. Deposit" << endl;
            cout << "3. Withdraw" << endl;
            cout << "4. Check Balance" << endl;
            cout << "5. Display Account Details" << endl;
            cout << "6. Update Account" << endl;
            cout << "7. Transaction History" << endl;
            cout << "8. Calculate Interest" << endl;
            cout << "9. Delete Account" << endl;
            cout << "10. Exit" << endl;

            int choice;

            cout << "Enter your choice: ";
            cin >> choice;

            switch (choice)
            {

                // ==================================
                // CREATE ACCOUNT
                // ==================================

            case 1:
            {

                int accountType;

                cout << endl;
                cout << "===== CREATE ACCOUNT =====" << endl;
                cout << "1. Normal Account" << endl;
                cout << "2. Savings Account" << endl;
                cout << "3. Current Account" << endl;

                cout << "Enter account type: ";
                cin >> accountType;

                if (accountType < 1 || accountType > 3)
                {
                    throw invalid_argument(
                        "Select a correct account type.");
                }

                // NORMAL ACCOUNT

                if (accountType == 1)
                {

                    int an;
                    string hn;
                    int bal;

                    getBasicAccountData(an, hn, bal);

                    bank.addAccount(
                        make_unique<BankAccount>(
                            an,
                            hn,
                            bal));
                }

                // SAVINGS ACCOUNT

                else if (accountType == 2)
                {

                    int an;
                    string hn;
                    int bal;

                    getBasicAccountData(an, hn, bal);

                    double interestRate;

                    cout << "Enter Interest Rate: ";
                    cin >> interestRate;

                    bank.addAccount(
                        make_unique<SavingsAccount>(
                            an,
                            hn,
                            bal,
                            interestRate));
                }

                // CURRENT ACCOUNT

                else if (accountType == 3)
                {

                    int an;
                    string hn;
                    int bal;

                    getBasicAccountData(an, hn, bal);

                    double overdraftLimit;

                    cout << "Enter Overdraft Limit: ";
                    cin >> overdraftLimit;

                    bank.addAccount(
                        make_unique<CurrentAccount>(
                            an,
                            hn,
                            bal,
                            overdraftLimit));
                }

                break;
            }

                // ==================================
                // DEPOSIT
                // ==================================

            case 2:
            {

                int id;
                int amount;

                cout << "Enter Account Number: ";
                cin >> id;

                cout << "Enter Amount to Deposit: ";
                cin >> amount;

                bank.depositToAccount(id, amount);

                break;
            }

                // ==================================
                // WITHDRAW
                // ==================================

            case 3:
            {

                int id;
                int amount;

                cout << "Enter Account Number: ";
                cin >> id;

                cout << "Enter Amount to Withdraw: ";
                cin >> amount;

                bank.withdrawFromAccount(id, amount);

                break;
            }

                // ==================================
                // CHECK BALANCE
                // ==================================

            case 4:
            {

                int id;

                cout << "Enter Account Number: ";
                cin >> id;

                bank.checkAccountBalance(id);

                break;
            }

                // ==================================
                // DISPLAY ACCOUNT DETAILS
                // ==================================

            case 5:
            {

                int id;

                cout << "Enter Account Number: ";
                cin >> id;

                bank.displayAccountDetails(id);

                break;
            }

                // ==================================
                // UPDATE ACCOUNT
                // ==================================

            case 6:
            {

                int id;
                string name;

                cout << "Enter Account Number: ";
                cin >> id;

                cout << "Enter New Holder Name: ";
                cin >> name;

                bank.updateAccount(id, name);

                break;
            }

                // ==================================
                // TRANSACTION HISTORY
                // ==================================

            case 7:
            {

                int id;

                cout << "Enter Account Number: ";
                cin >> id;

                bank.showTransactionHistory(id);

                break;
            }

                // ==================================
                // CALCULATE INTEREST
                // ==================================

            case 8:
            {

                int id;

                cout << "Enter Account Number: ";
                cin >> id;

                BankAccount &acc = bank.findAccount(id);

                SavingsAccount *savings =
                    dynamic_cast<SavingsAccount *>(&acc);

                if (savings)
                {

                    savings->calculateInterest();
                }
                else
                {

                    cout << "This is not a Savings Account."
                         << endl;
                }

                break;
            }

                // ==================================
                // DELETE ACCOUNT
                // ==================================

            case 9:
            {

                int id;

                cout << "Enter Account Number: ";
                cin >> id;

                bank.deleteAccount(id);

                cout << "Account deleted successfully!"
                     << endl;

                break;
            }

                // ==================================
                // EXIT
                // ==================================

            case 10:
            {

                cout << endl;
                cout << "Thank you for using the banking system!"
                     << endl;

                return 0;
            }

                // ==================================
                // INVALID CHOICE
                // ==================================

            default:
            {

                cout << "Invalid choice. "
                     << "Please select between 1 and 10."
                     << endl;

                break;
            }
            }
        }
        catch (const exception &e)
        {

            cout << endl;
            cout << "Error: " << e.what() << endl;
        }
    }

    return 0;
}