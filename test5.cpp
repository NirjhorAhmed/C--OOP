#include <iostream>
#include <string>

using namespace std;

class DigitalWallet {
private:
    string ownerID;    // Private member for owner's ID
    double balance;    // Private member for balance in dollars

    // Private helper function to check if balance is negative (overdraft)
    bool hasOverdraft() const {
        return balance < 0.0;
    }

public:
    // Constructor to set ID and initial balance (default balance is 0.0)
    DigitalWallet(const string& id, double initBal = 0.0) 
        : ownerID(id), balance(initBal) {
        // No additional code needed here
    }

    // Getter for ownerID (const function, doesn't change object)
    string getOwnerID() const {
        return ownerID;
    }

    // Getter for balance (const function)
    double getBalance() const {
        return balance;
    }

    // Setter for ownerID (takes const reference to avoid copying)
    void setOwnerID(const string& id) {
        if (id.empty()) {
            cout << "Error: ID cannot be empty." << endl;
            return;  // Simple error handling: don't set if empty
        }
        ownerID = id;
    }

    // Setter for balance
    void setBalance(double bal) {
        balance = bal;
        if (hasOverdraft()) {
            cout << "Warning: Balance set to negative value (overdraft)." << endl;
        }
    }

    // Destructor to log closing balance
    ~DigitalWallet() {
        cout << "Closing wallet for ID " << ownerID << " with final balance: $" << balance << endl;
    }

    // Binary + operator for deposit (wallet + amount)
    // Defined as member, but to support commutative, we'll use friends later
    DigitalWallet operator+(double amount) const {
        DigitalWallet newWallet = *this;  // Copy current wallet
        newWallet.balance += amount;      // Add amount
        return newWallet;                 // Return new wallet
    }

    // Binary - operator for withdrawal
    DigitalWallet operator-(double amount) const {
        DigitalWallet newWallet = *this;  // Copy current wallet
        newWallet.balance -= amount;      // Subtract amount
        if (newWallet.hasOverdraft()) {
            cout << "Warning: Withdrawal results in overdraft." << endl;
        }
        return newWallet;                 // Return new wallet (allow overdraft)
    }

    // Binary * operator for interest (wallet * rate)
    DigitalWallet operator*(double rate) const {
        DigitalWallet newWallet = *this;  // Copy current wallet
        newWallet.balance *= rate;        // Apply interest
        return newWallet;                 // Return new wallet
    }

    // Type conversion operator to long (balance in cents)
    operator long() const {
        // Multiply by 100 and cast to long (add 0.5 for simple rounding)
        return static_cast<long>(balance * 100 + (balance >= 0 ? 0.5 : -0.5));
    }

    // Function to check and print wallet status
    void checkStatus() const {
        cout << "Wallet Status - ID: " << ownerID << ", Balance: $" << balance;
        if (hasOverdraft()) {
            cout << " (Overdraft)";
        }
        cout << endl;
    }
};

// Friend function for amount + wallet (commutative +)
DigitalWallet operator+(double amount, const DigitalWallet& wallet) {
    return wallet + amount;  // Reuse the member + operator
}

int main() {
    // Example usage as per the problem
    DigitalWallet w1("Student123", 100.0);  // Create wallet with ID and initial balance
    w1.checkStatus();  // Output: Wallet Status - ID: Student123, Balance: $100

    DigitalWallet w2 = w1 + 50.0;  // Deposit 50
    w2.checkStatus();  // Output: Wallet Status - ID: Student123, Balance: $150

    w2 = 50.0 + w1;  // Deposit 50 (commutative)
    w2.checkStatus();  // Same as above

    w2 = w1 - 12.50;  // Withdraw 12.50
    w2.checkStatus();  // Output: Wallet Status - ID: Student123, Balance: $87.5

    w2 = w1 - 150.0;  // Withdraw causing overdraft
    // Output: Warning: Withdrawal results in overdraft.
    w2.checkStatus();  // Output: Wallet Status - ID: Student123, Balance: $-50 (Overdraft)

    w2 = w1 * 1.05;  // Apply 5% interest
    w2.checkStatus();  // Output: Wallet Status - ID: Student123, Balance: $105

    long totalCents = w1;  // Convert to cents
    cout << "Total cents: " << totalCents << endl;  // Output: Total cents: 10000

    return 0;
}

/*   friend ostream& operator<<(ostream& os, const DigitalWallet& wallet);
};

// definition
ostream& operator<<(ostream& os, const DigitalWallet& wallet) {
    os << "Wallet Balance: $" << wallet.balance;
    return os;
}
*/