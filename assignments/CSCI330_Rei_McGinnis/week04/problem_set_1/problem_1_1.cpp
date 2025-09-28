#include <cstdio>
#include <cstring>
#include <exception>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>

class TransactionLogger {
 public:
  TransactionLogger() {
    printf("Creating TransactionLogger\n");
    logFile.open("transaction_log.log", std::ios::out | std::ios::app);
  }

  void write(const std::string& message) {
    if (logFile.is_open()) {
      logFile << message;
    }
  }

  ~TransactionLogger() {
    printf("Destroying TransactionLogger\n");
    if (logFile.is_open()) {
      logFile.close();
    }
  }

 private:
  std::fstream logFile;
};

class BankAccount {
 public:
  double balance;
  int accountNumber;
  char accountHolderFName[50];
  char accountHolderLName[50];
  BankAccount() {
    static int lastAccountNumber = 1000;
    lastAccountNumber = lastAccountNumber + 1;
    accountNumber = lastAccountNumber;
    balance = 0.0;
  }

  BankAccount(double initialBalance) {
    static int lastAccountNumber = 1000;
    lastAccountNumber = lastAccountNumber + 1;
    accountNumber = lastAccountNumber;
    balance = initialBalance;
  }

  BankAccount(double initialBalance, const char* fName, const char* lName) {
    static int lastAccountNumber = 1000;
    lastAccountNumber = lastAccountNumber + 1;
    accountNumber = lastAccountNumber;
    balance = initialBalance;
    strncpy(accountHolderFName, fName, sizeof(accountHolderFName) - 1);
    accountHolderFName[sizeof(accountHolderFName) - 1] = '\0';
    strncpy(accountHolderLName, lName, sizeof(accountHolderLName) - 1);
    accountHolderLName[sizeof(accountHolderLName) - 1] = '\0';
  }

  void deposit(double amount) { balance += amount; }

  virtual bool withdrawl(double amount) = 0;

  void applyOverDraftFee() {
    if (balance < 0) {
      balance -= 35.0;  // Apply a $35 overdraft fee
    }
  };

  static bool transfer(BankAccount& from, BankAccount& to, double amount) {
    TransactionLogger logger;
    logger.write("Attempting transfer from #" +
                 std::to_string(from.accountNumber) + " -->  #" +
                 std::to_string(to.accountNumber) + "\n");
    try {
      if (amount > from.balance) {
        throw std::runtime_error("Insufficient funds for transfer");
      }
    } catch (const std::runtime_error& e) {
      logger.write("Error: Insufficient funds for transfer\n");
      return false;
    }
    from.withdrawl(amount);
    to.deposit(amount);
    logger.write("Successfully transferred the funds from #" +
                 std::to_string(from.accountNumber) + " -->  #" +
                 std::to_string(to.accountNumber) + "\n");
    return true;
  }

  virtual void printAccountInfo() {
    printf("Account Number: %d\n", accountNumber);
    printf("Account Holder: %s %s\n", accountHolderFName, accountHolderLName);
    printf("Balance: $%.2f\n", balance);
  }

  virtual ~BankAccount() { printf("Destroying BankAccount\n"); }
};
class SavingsAccount : public BankAccount {
 public:
  double interestRate;
  SavingsAccount() : BankAccount() { interestRate = 0.01; }
  SavingsAccount(double initialBalance) : BankAccount(initialBalance) {
    interestRate = 0.01;
  }

  SavingsAccount(double initialBalance, const char* fName, const char* lName)
      : BankAccount(initialBalance, fName, lName) {
    interestRate = 0.01;
  }

  void applyInterest() { balance += balance * interestRate; }
  bool withdrawl(double amount) override {
    TransactionLogger logger;
    logger.write("Withdrawing from #" + std::to_string(accountNumber) + "\n");
    balance -= amount;
    return true;
  }

  void printAccountInfo() override {
    BankAccount::printAccountInfo();
    printf("Interest Rate: %.2f%%\n", interestRate * 100);
    printf("Account Type: Savings Account\n\n");
  }

  ~SavingsAccount() override { printf("Destroying SavingsAccount\n"); }
};
class CheckingAccount : public BankAccount {
 public:
  CheckingAccount() : BankAccount() {}

  CheckingAccount(double initialBalance) : BankAccount(initialBalance) {}

  CheckingAccount(double initialBalance, const char* fName, const char* lName)
      : BankAccount(initialBalance, fName, lName) {}

  bool withdrawl(double amount) override {
    TransactionLogger logger;
    logger.write("Attempting withdrawal from #" +
                 std::to_string(accountNumber) + "\n");
    try {
      if (amount > balance) {
        throw std::runtime_error("Insufficient funds");
      }
    } catch (const std::runtime_error& e) {
      return false;
    }
    balance -= amount;
    return true;
  }

  void printAccountInfo() override {
    BankAccount::printAccountInfo();
    printf("Account Type: Checking Account\n\n");
  }

  ~CheckingAccount() override { printf("Destroying CheckingAccount\n"); }
};
class BusinessAccount : public BankAccount {
 public:
  double transactionLimit;
  BusinessAccount() : BankAccount() { transactionLimit = -500.0; }
  BusinessAccount(double initialBalance) : BankAccount(initialBalance) {
    transactionLimit = 500.0;
  }
  BusinessAccount(double initialBalance, const char* fName, const char* lName)
      : BankAccount(initialBalance, fName, lName) {
    transactionLimit = 500.0;
  }
  void setOverdraftLimit(double limit) { transactionLimit = limit; }
  bool withdrawl(double amount) override {
    TransactionLogger logger;
    logger.write("Attempting withdrawal from #" +
                 std::to_string(accountNumber) + "\n");
    try {
      if (amount > transactionLimit) {
        throw std::runtime_error("Transaction limit exceeded");
      }
    } catch (const std::runtime_error& e) {
      logger.write("Error: Transaction limit exceeded\n");
      return false;
    }
    balance -= amount;
    logger.write("Successfully withdrew amount\n");
    return true;
  }

  void printAccountInfo() override {
    BankAccount::printAccountInfo();
    printf("Transaction Limit: $%.2f\n", transactionLimit);
    printf("Account Type: Business Account\n\n");
  }

  ~BusinessAccount() override { printf("Destroying BusinessAccount\n"); }
};

// i understand the idea of preventing concurrent acess but im curious about how
// that would happen in a program like this

int main() {
  CheckingAccount account1(1000.0, "John", "Doe");
  SavingsAccount account2(1500.0, "Jane", "Smith");
  BusinessAccount account3(5000.0, "Alice", "Johnson");
  account1.printAccountInfo();
  account2.printAccountInfo();
  account3.printAccountInfo();
  account1.withdrawl(200.0);
  account2.applyInterest();
  account3.withdrawl(600.0);
  BankAccount::transfer(account1, account2, 300.0);
  account1.applyOverDraftFee();
  account3.applyOverDraftFee();
  account1.printAccountInfo();
  account2.printAccountInfo();
  account3.printAccountInfo();
  return 0;
}