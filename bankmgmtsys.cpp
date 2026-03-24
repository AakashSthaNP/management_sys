/*  ============================================================
 *   BANKING MANAGEMENT SYSTEM  –  C++
 *   • Accounts stored in binary file   (accounts.dat)
 *   • Every transaction logged in text  (transactions.log)
 *  ============================================================*/

#include <iostream>
#include <fstream>
#include <iomanip>
#include <cstring>
#include <ctime>
#include <string>
#include <limits>
#include <cstdio>
#include <vector>

using namespace std;

// ─── Constants ──────────────────────────────────────────────────
const char*  ACCOUNTS_FILE     = "accounts.dat";
const char*  TRANSACTIONS_FILE = "transactions.log";
const char*  TEMP_FILE         = "temp.dat";
const double MIN_BALANCE       = 100.00;

// ─── Utility helpers ────────────────────────────────────────────
string getCurrentDateTime() {
    time_t now = time(0);
    struct tm* t = localtime(&now);
    char buf[64];
    strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", t);
    return string(buf);
}

void clearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

void pause() {
    cout << "\n  Press ENTER to continue...";
    cin.get();
}

void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void printLine(char ch = '=', int len = 60) {
    cout << "  ";
    for (int i = 0; i < len; i++) cout << ch;
    cout << endl;
}

// =================================================================
//                       ACCOUNT  CLASS
//   (POD-safe layout so binary read/write works correctly)
// =================================================================
class Account {
    int    accNumber;
    char   firstName[30];
    char   lastName[30];
    char   address[100];
    char   phone[20];
    char   email[50];
    int    age;
    char   gender;          // M / F
    char   accType;         // S = Savings, C = Current
    double balance;
    char   createdOn[30];
    int    pin;
    bool   active;

public:
    Account();

    /* ---------- Getters ---------- */
    int         getAccNo()      const { return accNumber; }
    string      getFullName()   const { return string(firstName) + " " + string(lastName); }
    const char* getFirstName()  const { return firstName; }
    const char* getLastName()   const { return lastName; }
    const char* getAddress()    const { return address; }
    const char* getPhone()      const { return phone; }
    const char* getEmail()      const { return email; }
    int         getAge()        const { return age; }
    char        getGender()     const { return gender; }
    char        getAccType()    const { return accType; }
    double      getBalance()    const { return balance; }
    const char* getCreatedOn()  const { return createdOn; }
    int         getPin()        const { return pin; }
    bool        isActive()      const { return active; }

    /* ---------- Setters ---------- */
    void setAccNo(int n)                { accNumber = n; }
    void setFirstName(const char* s)    { strncpy(firstName, s, 29); firstName[29] = '\0'; }
    void setLastName(const char* s)     { strncpy(lastName, s, 29);  lastName[29]  = '\0'; }
    void setAddress(const char* s)      { strncpy(address, s, 99);   address[99]   = '\0'; }
    void setPhone(const char* s)        { strncpy(phone, s, 19);     phone[19]     = '\0'; }
    void setEmail(const char* s)        { strncpy(email, s, 49);     email[49]     = '\0'; }
    void setAge(int a)                  { age = a; }
    void setGender(char g)              { gender = g; }
    void setAccType(char t)             { accType = t; }
    void setBalance(double b)           { balance = b; }
    void setPin(int p)                  { pin = p; }
    void setActive(bool a)              { active = a; }
    void setCreatedOn(const char* s)    { strncpy(createdOn, s, 29); createdOn[29] = '\0'; }

    /* ---------- Operations ---------- */
    void deposit(double amt)            { balance += amt; }
    bool withdraw(double amt) {
        if (amt > balance - MIN_BALANCE) return false;
        balance -= amt;
        return true;
    }

    /* ---------- Display ---------- */
    void showFull() const;
    void showBrief() const;
};

// ─── Account default constructor ────────────────────────────────
Account::Account()
    : accNumber(0), age(0), gender('M'), accType('S'),
      balance(0.0), pin(0), active(true)
{
    memset(firstName,  0, sizeof(firstName));
    memset(lastName,   0, sizeof(lastName));
    memset(address,    0, sizeof(address));
    memset(phone,      0, sizeof(phone));
    memset(email,      0, sizeof(email));
    memset(createdOn,  0, sizeof(createdOn));
}

// ─── Show full account details ──────────────────────────────────
void Account::showFull() const {
    printLine('=');
    cout << "         A C C O U N T   D E T A I L S\n";
    printLine('=');
    cout << "  Account Number  : " << accNumber << endl;
    cout << "  Account Holder  : " << firstName << " " << lastName << endl;
    cout << "  Age / Gender    : " << age << " / "
         << (gender == 'M' ? "Male" : "Female") << endl;
    cout << "  Address         : " << address << endl;
    cout << "  Phone           : " << phone << endl;
    cout << "  Email           : " << email << endl;
    cout << "  Account Type    : "
         << (accType == 'S' ? "Savings" : "Current") << endl;
    cout << "  Balance         : $" << fixed << setprecision(2)
         << balance << endl;
    cout << "  PIN             : " << pin << endl;
    cout << "  Created On      : " << createdOn << endl;
    cout << "  Status          : "
         << (active ? "Active" : "Closed") << endl;
    printLine('=');
}

// ─── Show one-line summary ─────────────────────────────────────
void Account::showBrief() const {
    cout << "  " << left
         << setw(8)  << accNumber  << "| "
         << setw(24) << getFullName() << "| "
         << setw(9)  << (accType == 'S' ? "Savings" : "Current") << "| $"
         << right << setw(12) << fixed << setprecision(2) << balance << " | "
         << left  << setw(7) << (active ? "Active" : "Closed")
         << endl;
}

// =================================================================
//                   BANKING  SYSTEM  CLASS
// =================================================================
class BankingSystem {

    /* ---- internal helpers ---- */
    void logTransaction(int accNo, const string& type,
                        double amount, double balAfter);
    int  nextAccNumber();
    bool findAccount(int accNo, Account& out);
    bool updateAccount(const Account& acc);

public:
    void createAccount();
    void depositMoney();
    void withdrawMoney();
    void checkBalance();
    void showAccountDetails();
    void modifyAccount();
    void closeAccount();
    void listAllAccounts();
    void viewTransactions();
    void searchByName();
    void transferFunds();

    void run();              // main menu loop
};

// ─── Log every transaction to text file ────────────────────────
void BankingSystem::logTransaction(int accNo, const string& type,
                                   double amount, double balAfter)
{
    ofstream fout(TRANSACTIONS_FILE, ios::app);
    if (!fout) return;
    fout << getCurrentDateTime()
         << " | ACC#" << accNo
         << " | " << left << setw(18) << type
         << " | Amt: $"  << right << fixed << setprecision(2) << setw(12) << amount
         << " | Bal: $"  << setw(12) << balAfter
         << endl;
    fout.close();
}

// ─── Get next available account number ─────────────────────────
int BankingSystem::nextAccNumber() {
    ifstream fin(ACCOUNTS_FILE, ios::binary);
    if (!fin) return 10001;

    Account acc;
    int maxNo = 10000;
    while (fin.read(reinterpret_cast<char*>(&acc), sizeof(Account)))
        if (acc.getAccNo() > maxNo) maxNo = acc.getAccNo();
    fin.close();
    return maxNo + 1;
}

// ─── Find an account by number ─────────────────────────────────
bool BankingSystem::findAccount(int accNo, Account& out) {
    ifstream fin(ACCOUNTS_FILE, ios::binary);
    if (!fin) return false;

    while (fin.read(reinterpret_cast<char*>(&out), sizeof(Account))) {
        if (out.getAccNo() == accNo && out.isActive()) {
            fin.close();
            return true;
        }
    }
    fin.close();
    return false;
}

// ─── Overwrite an existing record (same accNo) ────────────────
bool BankingSystem::updateAccount(const Account& acc) {
    fstream file(ACCOUNTS_FILE, ios::binary | ios::in | ios::out);
    if (!file) return false;

    Account temp;
    while (file.read(reinterpret_cast<char*>(&temp), sizeof(Account))) {
        if (temp.getAccNo() == acc.getAccNo()) {
            // move write pointer back by one record
            int pos = (int)file.tellg() - (int)sizeof(Account);
            file.seekp(pos, ios::beg);
            file.write(reinterpret_cast<const char*>(&acc), sizeof(Account));
            file.close();
            return true;
        }
    }
    file.close();
    return false;
}

// =================================================================
//                    1.  C R E A T E   A C C O U N T
// =================================================================
void BankingSystem::createAccount() {
    clearScreen();
    Account acc;
    string tmp;

    printLine('=');
    cout << "          O P E N   N E W   A C C O U N T\n";
    printLine('=');

    int newNo = nextAccNumber();
    acc.setAccNo(newNo);
    cout << "  Your Account Number will be : " << newNo << "\n\n";

    cout << "  First Name       : "; getline(cin, tmp); acc.setFirstName(tmp.c_str());
    cout << "  Last Name        : "; getline(cin, tmp); acc.setLastName(tmp.c_str());

    int age;
    cout << "  Age              : "; cin >> age; clearInput();
    if (age < 18) {
        cout << "\n  [!] Must be at least 18 years old.\n";
        pause(); return;
    }
    acc.setAge(age);

    char g;
    cout << "  Gender (M/F)     : "; cin >> g; clearInput();
    acc.setGender(toupper(g));

    cout << "  Address          : "; getline(cin, tmp); acc.setAddress(tmp.c_str());
    cout << "  Phone            : "; getline(cin, tmp); acc.setPhone(tmp.c_str());
    cout << "  Email            : "; getline(cin, tmp); acc.setEmail(tmp.c_str());

    char t;
    cout << "  Account Type (S=Savings / C=Current) : "; cin >> t; clearInput();
    acc.setAccType(toupper(t));

    double initDep;
    cout << "  Initial Deposit  : $";
    cin >> initDep; clearInput();
    if (initDep < MIN_BALANCE) {
        cout << "\n  [!] Minimum initial deposit is $"
             << fixed << setprecision(2) << MIN_BALANCE << "\n";
        pause(); return;
    }
    acc.setBalance(initDep);

    int pin;
    cout << "  Set 4-digit PIN  : "; cin >> pin; clearInput();
    if (pin < 1000 || pin > 9999) {
        cout << "\n  [!] PIN must be a 4-digit number.\n";
        pause(); return;
    }
    acc.setPin(pin);

    string dt = getCurrentDateTime();
    acc.setCreatedOn(dt.c_str());
    acc.setActive(true);

    // ---- write to file ----
    ofstream fout(ACCOUNTS_FILE, ios::binary | ios::app);
    if (!fout) {
        cout << "\n  [ERROR] Cannot open accounts file!\n";
        pause(); return;
    }
    fout.write(reinterpret_cast<const char*>(&acc), sizeof(Account));
    fout.close();

    logTransaction(newNo, "ACCOUNT OPENED", initDep, initDep);

    cout << "\n  *** Account created successfully! ***\n";
    acc.showFull();
    pause();
}

// =================================================================
//                    2.  D E P O S I T
// =================================================================
void BankingSystem::depositMoney() {
    clearScreen();
    printLine('=');
    cout << "              D E P O S I T   M O N E Y\n";
    printLine('=');

    int accNo;
    cout << "  Enter Account Number : "; cin >> accNo; clearInput();

    Account acc;
    if (!findAccount(accNo, acc)) {
        cout << "\n  [!] Account not found or is closed.\n";
        pause(); return;
    }

    int pin;
    cout << "  Enter PIN            : "; cin >> pin; clearInput();
    if (pin != acc.getPin()) {
        cout << "\n  [!] Incorrect PIN!\n";
        pause(); return;
    }

    cout << "\n  Account Holder : " << acc.getFullName() << endl;
    cout << "  Current Balance: $" << fixed << setprecision(2)
         << acc.getBalance() << endl;

    double amt;
    cout << "\n  Deposit Amount : $"; cin >> amt; clearInput();
    if (amt <= 0) {
        cout << "\n  [!] Invalid amount.\n";
        pause(); return;
    }

    acc.deposit(amt);
    updateAccount(acc);
    logTransaction(accNo, "DEPOSIT", amt, acc.getBalance());

    cout << "\n  *** Deposit successful! ***\n";
    cout << "  New Balance    : $" << fixed << setprecision(2)
         << acc.getBalance() << endl;
    pause();
}

// =================================================================
//                    3.  W I T H D R A W
// =================================================================
void BankingSystem::withdrawMoney() {
    clearScreen();
    printLine('=');
    cout << "            W I T H D R A W   M O N E Y\n";
    printLine('=');

    int accNo;
    cout << "  Enter Account Number : "; cin >> accNo; clearInput();

    Account acc;
    if (!findAccount(accNo, acc)) {
        cout << "\n  [!] Account not found or is closed.\n";
        pause(); return;
    }

    int pin;
    cout << "  Enter PIN            : "; cin >> pin; clearInput();
    if (pin != acc.getPin()) {
        cout << "\n  [!] Incorrect PIN!\n";
        pause(); return;
    }

    cout << "\n  Account Holder : " << acc.getFullName() << endl;
    cout << "  Current Balance: $" << fixed << setprecision(2)
         << acc.getBalance() << endl;
    cout << "  Min. Balance   : $" << MIN_BALANCE << endl;

    double amt;
    cout << "\n  Withdraw Amount: $"; cin >> amt; clearInput();
    if (amt <= 0) {
        cout << "\n  [!] Invalid amount.\n";
        pause(); return;
    }

    if (!acc.withdraw(amt)) {
        cout << "\n  [!] Insufficient funds! Must maintain $"
             << MIN_BALANCE << " minimum.\n";
        pause(); return;
    }

    updateAccount(acc);
    logTransaction(accNo, "WITHDRAWAL", amt, acc.getBalance());

    cout << "\n  *** Withdrawal successful! ***\n";
    cout << "  New Balance    : $" << fixed << setprecision(2)
         << acc.getBalance() << endl;
    pause();
}

// =================================================================
//                    4.  C H E C K   B A L A N C E
// =================================================================
void BankingSystem::checkBalance() {
    clearScreen();
    printLine('=');
    cout << "            C H E C K   B A L A N C E\n";
    printLine('=');

    int accNo;
    cout << "  Enter Account Number : "; cin >> accNo; clearInput();

    Account acc;
    if (!findAccount(accNo, acc)) {
        cout << "\n  [!] Account not found or is closed.\n";
        pause(); return;
    }

    int pin;
    cout << "  Enter PIN            : "; cin >> pin; clearInput();
    if (pin != acc.getPin()) {
        cout << "\n  [!] Incorrect PIN!\n";
        pause(); return;
    }

    cout << "\n  Account Number : " << acc.getAccNo() << endl;
    cout << "  Account Holder : " << acc.getFullName() << endl;
    cout << "  Account Type   : "
         << (acc.getAccType() == 'S' ? "Savings" : "Current") << endl;
    printLine('-');
    cout << "  Available Balance : $" << fixed << setprecision(2)
         << acc.getBalance() << endl;
    printLine('-');
    pause();
}

// =================================================================
//                    5.  A C C O U N T   D E T A I L S.
// =================================================================
void BankingSystem::showAccountDetails() {
    clearScreen();
    int accNo;
    cout << "\n  Enter Account Number : "; cin >> accNo; clearInput();

    Account acc;
    if (!findAccount(accNo, acc)) {
        cout << "\n  [!] Account not found or is closed.\n";
        pause(); return;
    }

    int pin;
    cout << "  Enter PIN            : "; cin >> pin; clearInput();
    if (pin != acc.getPin()) {
        cout << "\n  [!] Incorrect PIN!\n";
        pause(); return;
    }

    acc.showFull();
    pause();
}

// =================================================================
//                    6.  M O D I F Y   A C C O U N T
// =================================================================
void BankingSystem::modifyAccount() {
    clearScreen();
    printLine('=');
    cout << "          M O D I F Y   A C C O U N T\n";
    printLine('=');

    int accNo;
    cout << "  Enter Account Number : "; cin >> accNo; clearInput();

    Account acc;
    if (!findAccount(accNo, acc)) {
        cout << "\n  [!] Account not found or is closed.\n";
        pause(); return;
    }

    int pin;
    cout << "  Enter PIN            : "; cin >> pin; clearInput();
    if (pin != acc.getPin()) {
        cout << "\n  [!] Incorrect PIN!\n";
        pause(); return;
    }

    cout << "\n  Current Details:\n";
    acc.showFull();

    string tmp;
    int choice;
    cout << "\n  What do you want to modify?\n";
    cout << "  1. Name\n";
    cout << "  2. Address\n";
    cout << "  3. Phone\n";
    cout << "  4. Email\n";
    cout << "  5. PIN\n";
    cout << "  0. Cancel\n";
    cout << "\n  Choice: "; cin >> choice; clearInput();

    switch (choice) {
        case 1:
            cout << "  New First Name : "; getline(cin, tmp);
            acc.setFirstName(tmp.c_str());
            cout << "  New Last Name  : "; getline(cin, tmp);
            acc.setLastName(tmp.c_str());
            break;
        case 2:
            cout << "  New Address    : "; getline(cin, tmp);
            acc.setAddress(tmp.c_str());
            break;
        case 3:
            cout << "  New Phone      : "; getline(cin, tmp);
            acc.setPhone(tmp.c_str());
            break;
        case 4:
            cout << "  New Email      : "; getline(cin, tmp);
            acc.setEmail(tmp.c_str());
            break;
        case 5: {
            int np;
            cout << "  New 4-digit PIN: "; cin >> np; clearInput();
            if (np < 1000 || np > 9999) {
                cout << "\n  [!] Invalid PIN.\n"; pause(); return;
            }
            acc.setPin(np);
            break;
        }
        default:
            cout << "  Cancelled.\n"; pause(); return;
    }

    updateAccount(acc);
    logTransaction(accNo, "ACCOUNT MODIFIED", 0, acc.getBalance());

    cout << "\n  *** Account modified successfully! ***\n";
    acc.showFull();
    pause();
}

// =================================================================
//                    7.  C L O S E   A C C O U N T
// =================================================================
void BankingSystem::closeAccount() {
    clearScreen();
    printLine('=');
    cout << "          C L O S E   A C C O U N T\n";
    printLine('=');

    int accNo;
    cout << "  Enter Account Number : "; cin >> accNo; clearInput();

    Account acc;
    if (!findAccount(accNo, acc)) {
        cout << "\n  [!] Account not found or already closed.\n";
        pause(); return;
    }

    int pin;
    cout << "  Enter PIN            : "; cin >> pin; clearInput();
    if (pin != acc.getPin()) {
        cout << "\n  [!] Incorrect PIN!\n";
        pause(); return;
    }

    acc.showFull();

    char confirm;
    cout << "\n  Are you sure you want to CLOSE this account? (Y/N): ";
    cin >> confirm; clearInput();

    if (toupper(confirm) != 'Y') {
        cout << "  Cancelled.\n"; pause(); return;
    }

    double finalBal = acc.getBalance();
    acc.setBalance(0);
    acc.setActive(false);
    updateAccount(acc);

    logTransaction(accNo, "ACCOUNT CLOSED", finalBal, 0);

    cout << "\n  *** Account #" << accNo << " has been closed. ***\n";
    cout << "  Final amount returned: $" << fixed << setprecision(2)
         << finalBal << endl;
    pause();
}

// =================================================================
//                    8.  L I S T   A L L   A C C O U N T S
// =================================================================
void BankingSystem::listAllAccounts() {
    clearScreen();
    printLine('=');
    cout << "        A L L   A C C O U N T   L I S T\n";
    printLine('=');

    ifstream fin(ACCOUNTS_FILE, ios::binary);
    if (!fin) {
        cout << "\n  No accounts found.\n";
        pause(); return;
    }

    cout << "  " << left
         << setw(8)  << "ACC#"  << "| "
         << setw(24) << "HOLDER NAME" << "| "
         << setw(9)  << "TYPE"  << "| "
         << setw(14) << "BALANCE" << "| "
         << setw(7)  << "STATUS" << endl;
    printLine('-');

    Account acc;
    int count = 0;
    double totalBalance = 0;
    while (fin.read(reinterpret_cast<char*>(&acc), sizeof(Account))) {
        acc.showBrief();
        if (acc.isActive()) totalBalance += acc.getBalance();
        count++;
    }
    fin.close();

    printLine('-');
    cout << "  Total Accounts : " << count << endl;
    cout << "  Total Balance  : $" << fixed << setprecision(2)
         << totalBalance << "  (active accounts)\n";
    printLine('=');
    pause();
}

// =================================================================
//                    9.  T R A N S A C T I O N   H I S T O R Y
// =================================================================
void BankingSystem::viewTransactions() {
    clearScreen();
    printLine('=');
    cout << "       T R A N S A C T I O N   H I S T O R Y\n";
    printLine('=');

    cout << "\n  1. View ALL transactions\n";
    cout << "  2. View transactions for a specific account\n";
    cout << "\n  Choice: ";
    int choice; cin >> choice; clearInput();

    ifstream fin(TRANSACTIONS_FILE);
    if (!fin) {
        cout << "\n  No transaction history found.\n";
        pause(); return;
    }

    cout << endl;
    printLine('-');

    string line;
    int count = 0;

    if (choice == 2) {
        int accNo;
        cout << "  Enter Account Number: "; cin >> accNo; clearInput();
        string search = "ACC#" + to_string(accNo);
        cout << endl;

        while (getline(fin, line)) {
            if (line.find(search) != string::npos) {
                cout << "  " << line << endl;
                count++;
            }
        }
    } else {
        while (getline(fin, line)) {
            cout << "  " << line << endl;
            count++;
        }
    }

    fin.close();
    printLine('-');
    cout << "  Total records shown: " << count << endl;
    pause();
}

// =================================================================
//                   10.  S E A R C H   B Y   N A M E
// =================================================================
void BankingSystem::searchByName() {
    clearScreen();
    printLine('=');
    cout << "         S E A R C H   B Y   N A M E\n";
    printLine('=');

    string query;
    cout << "  Enter name to search: "; getline(cin, query);

    // convert query to lowercase for case-insensitive search
    string queryLower = query;
    for (auto& c : queryLower) c = tolower(c);

    ifstream fin(ACCOUNTS_FILE, ios::binary);
    if (!fin) {
        cout << "\n  No accounts found.\n";
        pause(); return;
    }

    cout << endl;
    cout << "  " << left
         << setw(8)  << "ACC#"  << "| "
         << setw(24) << "HOLDER NAME" << "| "
         << setw(9)  << "TYPE"  << "| "
         << setw(14) << "BALANCE" << "| "
         << setw(7)  << "STATUS" << endl;
    printLine('-');

    Account acc;
    int found = 0;
    while (fin.read(reinterpret_cast<char*>(&acc), sizeof(Account))) {
        string fullName = acc.getFullName();
        string nameLower = fullName;
        for (auto& c : nameLower) c = tolower(c);

        if (nameLower.find(queryLower) != string::npos) {
            acc.showBrief();
            found++;
        }
    }
    fin.close();

    printLine('-');
    cout << "  " << found << " account(s) found.\n";
    pause();
}

// =================================================================
//                   11.  T R A N S F E R   F U N D S
// =================================================================
void BankingSystem::transferFunds() {
    clearScreen();
    printLine('=');
    cout << "         T R A N S F E R   F U N D S\n";
    printLine('=');

    int fromNo, toNo;
    cout << "  From Account Number : "; cin >> fromNo; clearInput();

    Account fromAcc;
    if (!findAccount(fromNo, fromAcc)) {
        cout << "\n  [!] Sender account not found.\n";
        pause(); return;
    }

    int pin;
    cout << "  Enter PIN           : "; cin >> pin; clearInput();
    if (pin != fromAcc.getPin()) {
        cout << "\n  [!] Incorrect PIN!\n";
        pause(); return;
    }

    cout << "  To Account Number   : "; cin >> toNo; clearInput();
    if (fromNo == toNo) {
        cout << "\n  [!] Cannot transfer to same account.\n";
        pause(); return;
    }

    Account toAcc;
    if (!findAccount(toNo, toAcc)) {
        cout << "\n  [!] Receiver account not found.\n";
        pause(); return;
    }

    cout << "\n  Sender   : " << fromAcc.getFullName()
         << " (Bal: $" << fixed << setprecision(2) << fromAcc.getBalance() << ")\n";
    cout << "  Receiver : " << toAcc.getFullName() << "\n";

    double amt;
    cout << "\n  Transfer Amount: $"; cin >> amt; clearInput();
    if (amt <= 0) {
        cout << "\n  [!] Invalid amount.\n";
        pause(); return;
    }

    if (!fromAcc.withdraw(amt)) {
        cout << "\n  [!] Insufficient funds!\n";
        pause(); return;
    }

    toAcc.deposit(amt);

    updateAccount(fromAcc);
    updateAccount(toAcc);

    logTransaction(fromNo, "TRANSFER OUT -> #" + to_string(toNo),
                   amt, fromAcc.getBalance());
    logTransaction(toNo,   "TRANSFER IN  <- #" + to_string(fromNo),
                   amt, toAcc.getBalance());

    cout << "\n  *** Transfer successful! ***\n";
    cout << "  Sender   new balance : $" << fixed << setprecision(2)
         << fromAcc.getBalance() << endl;
    cout << "  Receiver new balance : $" << toAcc.getBalance() << endl;
    pause();
}

// =================================================================
//                       M A I N   M E N U
// =================================================================
void BankingSystem::run() {
    int choice;
    do {
        clearScreen();
        cout << endl;
        printLine('=');
        cout << "     B A N K I N G   M A N A G E M E N T   S Y S T E M\n";
        printLine('=');
        cout << "  |                                                    |\n";
        cout << "  |   1.  Open New Account                            |\n";
        cout << "  |   2.  Deposit Money                               |\n";
        cout << "  |   3.  Withdraw Money                              |\n";
        cout << "  |   4.  Check Balance                               |\n";
        cout << "  |   5.  Account Details                             |\n";
        cout << "  |   6.  Modify Account                              |\n";
        cout << "  |   7.  Close Account                               |\n";
        cout << "  |   8.  List All Accounts                           |\n";
        cout << "  |   9.  Transaction History                         |\n";
        cout << "  |  10.  Search Account by Name                      |\n";
        cout << "  |  11.  Transfer Funds                              |\n";
        cout << "  |   0.  Exit                                        |\n";
        cout << "  |                                                    |\n";
        printLine('=');
        cout << "\n  Enter your choice : ";
        cin >> choice; clearInput();

        switch (choice) {
            case 1:  createAccount();       break;
            case 2:  depositMoney();        break;
            case 3:  withdrawMoney();       break;
            case 4:  checkBalance();        break;
            case 5:  showAccountDetails();  break;
            case 6:  modifyAccount();       break;
            case 7:  closeAccount();        break;
            case 8:  listAllAccounts();     break;
            case 9:  viewTransactions();    break;
            case 10: searchByName();        break;
            case 11: transferFunds();       break;
            case 0:
                clearScreen();
                printLine('=');
                cout << "   Thank you for using Banking Management System!\n";
                cout << "                   Goodbye!\n";
                printLine('=');
                break;
            default:
                cout << "\n  [!] Invalid choice. Try again.\n";
                pause();
        }
    } while (choice != 0);
}

// =================================================================
//                          M A I N
// =================================================================
int main() {
    BankingSystem bank;
    bank.run();
    return 0;
}
