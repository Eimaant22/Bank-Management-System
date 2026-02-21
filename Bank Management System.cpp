#include <iostream>
#include <queue>
#include <string>
using namespace std;

// ======= Binary Search Tree for Customer Accounts =======
struct Customer {
    int accountNumber;
    string name;
    double balance;
    Customer* left;
    Customer* right;

    Customer(int accNum, string accName, double accBalance)
        : accountNumber(accNum), name(accName), balance(accBalance), left(NULL), right(NULL) {}
};

Customer* insertCustomer(Customer* root, int accountNumber, string name, double balance) {
    if (!root) return new Customer(accountNumber, name, balance);

    if (accountNumber < root->accountNumber)
        root->left = insertCustomer(root->left, accountNumber, name, balance);
    else if (accountNumber > root->accountNumber)
        root->right = insertCustomer(root->right, accountNumber, name, balance);

    return root;
}

Customer* searchCustomer(Customer* root, int accountNumber) {
    if (!root || root->accountNumber == accountNumber)
        return root;

    if (accountNumber < root->accountNumber)
        return searchCustomer(root->left, accountNumber);

    return searchCustomer(root->right, accountNumber);
}

void displayCustomers(Customer* root) {
    if (!root) return;
    displayCustomers(root->left);
    cout << "Account Number: " << root->accountNumber << ", Name: " << root->name
         << ", Balance: $" << root->balance << endl;
    displayCustomers(root->right);
}

// ======= Queue for Managing Transactions =======
struct Transaction {
    int accountNumber;
    string type;
    double amount;

    Transaction(int accNum, string t, double amt) : accountNumber(accNum), type(t), amount(amt) {}
};

queue<Transaction> transactionQueue;

void addTransaction(int accountNumber, string type, double amount) {
    transactionQueue.push(Transaction(accountNumber, type, amount));
    cout << "Transaction Deposit/Withdrawl : " << type << " $" << amount << " for account " << accountNumber << endl;
}

void processTransactions(Customer* root) {
    while (!transactionQueue.empty()) {
        Transaction t = transactionQueue.front();
        transactionQueue.pop();

        Customer* customer = searchCustomer(root, t.accountNumber);
        if (customer) {
            if (t.type == "d") {
                customer->balance += t.amount;
                cout << "Deposited $" << t.amount << " into account " << t.accountNumber << endl;
            } else if (t.type == "w") {
                if (customer->balance >= t.amount) {
                    customer->balance -= t.amount;
                    cout << "Withdrew $" << t.amount << " from account " << t.accountNumber << endl;
                } else {
                    cout << "Insufficient funds for account " << t.accountNumber << endl;
                }
            } else {
                cout << "Invalid transaction type for account " << t.accountNumber << endl;
            }
        } else {
            cout << "Account " << t.accountNumber << " not found!" << endl;
        }
    }
}

// ======= Array for Authentication =======
const int MAX_USERS = 10; // Maximum number of users
string usernames[MAX_USERS];
string passwords[MAX_USERS];
int userCount = 0;

void addLogin(string username, string password) {
    if (userCount < MAX_USERS) {
        usernames[userCount] = username;
        passwords[userCount] = password;
        userCount++;
        cout << "Login credentials added for user: " << username << endl;
    } else {
        cout << "User limit reached. Cannot add more logins.\n";
    }
}

bool authenticate(string username, string password) {
    for (int i = 0; i < userCount; i++) {
        if (usernames[i] == username && passwords[i] == password) {
            cout << "Authentication successful for user: " << username << endl;
            return true;
        }
    }
    cout << "Authentication failed for user: " << username << endl;
    return false;
}

// ======= Main Function =======
int main() {
    Customer* root = NULL;

    // Adding login credentials
    addLogin("admin", "admin123");
    addLogin("user1", "password1");

    // Authenticate user
    string username, password;
    cout << "Enter username: ";
    cin >> username;
    cout << "Enter password: ";
    cin >> password;

    if (!authenticate(username, password)) {
        cout << "Exiting program due to failed login." << endl;
        return 0;
    }

    // Main menu
    int choice;
    do {
        cout << "\n--- Bank Management System ---\n";
        cout << "1. Add Customer\n";
        cout << "2. Display All Customers\n";
        cout << "3. Add Transaction\n";
        cout << "4. Process Transactions\n";
        cout << "5. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1: {
                int accountNumber;
                string name;
                double balance;
                cout << "Enter account number: ";
                cin >> accountNumber;
                cout << "Enter name: ";
                cin.ignore();
                getline(cin, name);
                cout << "Enter initial balance: ";
                cin >> balance;
                root = insertCustomer(root, accountNumber, name, balance);
                cout << "Customer added successfully.\n";
                break;
            }
            case 2:
                cout << "\n--- Customer List ---\n";
                displayCustomers(root);
                break;
            case 3: {
                int accountNumber;
                string type;
                double amount;
                cout << "Enter account number: ";
                cin >> accountNumber;
                cout << "Enter transaction type ( d for Deposit / w for Withdraw): ";
                cin >> type;
                cout << "Enter amount: ";
                cin >> amount;
                addTransaction(accountNumber, type, amount);
                break;
            }
            case 4:
                cout << "\nProcessing transactions...\n";
                processTransactions(root);
                break;
            case 5:
                cout << "Exiting system. Goodbye!\n";
                break;
            default:
                cout << "Invalid choice. Please try again.\n";
        }
    } while (choice != 5);

    return 0;
}

