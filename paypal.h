/*
 * ============================================================
 *  paypal.h  -  Shared Header for Mini PayPal Web Backend
 *  OOP Concepts: Abstract class, Inheritance, Polymorphism,
 *                Encapsulation, Static vars, Operator Overloading,
 *                Friend functions, Copy constructor, File I/O
 * ============================================================
 */
#pragma once
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <map>
#include <algorithm>
#include <iomanip>
#include <cstdlib>

using namespace std;

static const string USERS_FILE = "/var/www/html/cgi-bin/data/users.txt";
static const string TRANS_FILE = "/var/www/html/cgi-bin/data/transactions.txt";

// ── CGI Utilities ────────────────────────────────────────────
string urlDecode(const string& s) {
    string result;
    for (size_t i = 0; i < s.size(); ++i) {
        if (s[i] == '%' && i + 2 < s.size()) {
            int val = 0;
            sscanf(s.substr(i+1,2).c_str(), "%x", &val);
            result += static_cast<char>(val);
            i += 2;
        } else if (s[i] == '+') {
            result += ' ';
        } else {
            result += s[i];
        }
    }
    return result;
}

map<string,string> parsePost() {
    map<string,string> params;
    const char* cl = getenv("CONTENT_LENGTH");
    int len = cl ? atoi(cl) : 0;
    if (len <= 0) return params;
    string body(len, '\0');
    cin.read(&body[0], len);
    istringstream ss(body);
    string token;
    while (getline(ss, token, '&')) {
        size_t eq = token.find('=');
        if (eq != string::npos)
            params[urlDecode(token.substr(0,eq))] = urlDecode(token.substr(eq+1));
    }
    return params;
}

string jsonStr(const string& s) {
    string r = "\"";
    for (char c : s) {
        if      (c == '"')  r += "\\\"";
        else if (c == '\\') r += "\\\\";
        else if (c == '\n') r += "\\n";
        else                r += c;
    }
    return r + "\"";
}

void printHeaders() {
    cout << "Content-Type: application/json\r\n"
         << "Access-Control-Allow-Origin: *\r\n"
         << "Access-Control-Allow-Methods: GET, POST, OPTIONS\r\n"
         << "\r\n";
}

// ============================================================
//  ABSTRACT BASE CLASS  -  PaymentMethod
//  Pure virtual functions cannot be instantiated directly.
// ============================================================
class PaymentMethod {
public:
    virtual double calculateFee(double amount) const = 0;  // pure virtual
    virtual string processPayment()            const = 0;  // pure virtual
    virtual string getName()                   const = 0;
    virtual ~PaymentMethod() {}
};

// ============================================================
//  DERIVED CLASS 1  -  CreditCard  (2% fee)
// ============================================================
class CreditCard : public PaymentMethod {
public:
    double calculateFee(double amount) const override { return amount * 0.02; }
    string processPayment()            const override { return "Credit Card payment processed"; }
    string getName()                   const override { return "Credit Card"; }
};

// ============================================================
//  DERIVED CLASS 2  -  UPI  (0% fee)
// ============================================================
class UPI : public PaymentMethod {
public:
    double calculateFee(double /*amount*/) const override { return 0.0; }
    string processPayment()                const override { return "UPI payment processed"; }
    string getName()                       const override { return "UPI"; }
};

// ============================================================
//  DERIVED CLASS 3  -  Crypto  (1.5% fee)
// ============================================================
class Crypto : public PaymentMethod {
public:
    double calculateFee(double amount) const override { return amount * 0.015; }
    string processPayment()            const override { return "Crypto payment processed"; }
    string getName()                   const override { return "Crypto"; }
};

// ============================================================
//  USER CLASS  -  Encapsulates wallet data
// ============================================================
class User {
public:
    string username;
    double balance;

    User(const string& name, double bal = 0.0)
        : username(name), balance(bal) {}

    // Copy constructor - explicit OOP requirement
    User(const User& other)
        : username(other.username), balance(other.balance) {}

    void deposit(double amount) { balance += amount; }

    bool deduct(double amount) {
        if (amount > balance) return false;
        balance -= amount;
        return true;
    }

    // Operator overloading + friend function: serialize User to stream
    friend ostream& operator<<(ostream& os, const User& u) {
        os << u.username << "|" << fixed << setprecision(2) << u.balance;
        return os;
    }
};

// ============================================================
//  TRANSACTION STRUCT
//  Member order matches constructor initializer list exactly
//  to avoid -Wreorder warnings.
// ============================================================
struct Transaction {
    string sender;      // must match initializer order
    string receiver;
    double amount;
    double fee;
    string method;
    string status;

    // Static variables: shared across ALL Transaction objects
    inline static int    totalTransactions = 0;
    inline static double totalRevenue      = 0.0;

    Transaction(const string& s, const string& r,
                double amt, double f,
                const string& m, const string& st)
        : sender(s), receiver(r),
          amount(amt), fee(f),
          method(m), status(st)
    {
        totalTransactions++;
        if (st == "Success") totalRevenue += f;
    }

    // Operator overloading + friend function: serialize Transaction
    friend ostream& operator<<(ostream& os, const Transaction& t) {
        os << t.sender << "|" << t.receiver << "|"
           << fixed << setprecision(2)
           << t.amount << "|" << t.fee << "|"
           << t.method << "|" << t.status;
        return os;
    }
};

// ── File I/O ─────────────────────────────────────────────────
vector<User> loadUsers() {
    vector<User> users;
    ifstream file(USERS_FILE);
    string line;
    while (getline(file, line)) {
        if (line.empty()) continue;
        size_t p = line.find('|');
        if (p != string::npos)
            users.emplace_back(line.substr(0,p), stod(line.substr(p+1)));
    }
    return users;
}

void saveUsers(const vector<User>& users) {
    ofstream file(USERS_FILE, ios::trunc);
    for (const auto& u : users) file << u << "\n";
}

vector<Transaction> loadTransactions() {
    vector<Transaction> txns;
    ifstream file(TRANS_FILE);
    string line;
    while (getline(file, line)) {
        if (line.empty()) continue;
        istringstream ss(line);
        string p[6]; int i = 0;
        while (i < 6 && getline(ss, p[i], '|')) i++;
        if (i == 6)
            txns.emplace_back(p[0], p[1], stod(p[2]), stod(p[3]), p[4], p[5]);
    }
    return txns;
}

void appendTransaction(const Transaction& t) {
    ofstream file(TRANS_FILE, ios::app);
    file << t << "\n";
}

// ── Helpers ───────────────────────────────────────────────────
User* findUser(vector<User>& users, const string& name) {
    string lo = name;
    transform(lo.begin(), lo.end(), lo.begin(), ::tolower);
    for (auto& u : users) {
        string ul = u.username;
        transform(ul.begin(), ul.end(), ul.begin(), ::tolower);
        if (ul == lo) return &u;
    }
    return nullptr;
}

PaymentMethod* createPaymentMethod(const string& key) {
    if (key == "creditcard") return new CreditCard();
    if (key == "upi")        return new UPI();
    if (key == "crypto")     return new Crypto();
    return nullptr;
}
