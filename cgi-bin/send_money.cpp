// send_money.cpp – CGI endpoint: POST { sender, receiver, amount, method }
// Demonstrates POLYMORPHISM: fee calculated via PaymentMethod base pointer
#include "../paypal.h"

int main() {
    printHeaders();

    auto   params   = parsePost();
    string sender   = params["sender"];
    string receiver = params["receiver"];
    string amtStr   = params["amount"];
    string method   = params["method"];   // "creditcard" | "upi" | "crypto"

    if (sender.empty() || receiver.empty() || amtStr.empty() || method.empty()) {
        cout << R"({"success":false,"message":"All fields are required"})";
        return 0;
    }

    double amount = 0.0;
    try { amount = stod(amtStr); } catch (...) {
        cout << R"({"success":false,"message":"Invalid amount"})";
        return 0;
    }
    if (amount <= 0) {
        cout << R"({"success":false,"message":"Amount must be greater than zero"})";
        return 0;
    }

    // POLYMORPHISM: base-class pointer to a derived object
    PaymentMethod* pm = createPaymentMethod(method);
    if (!pm) {
        cout << R"({"success":false,"message":"Invalid payment method"})";
        return 0;
    }

    auto  users    = loadUsers();
    User* sndUser  = findUser(users, sender);
    User* rcvUser  = findUser(users, receiver);

    if (!sndUser) {
        cout << R"({"success":false,"message":"Sender not found"})";
        delete pm; return 0;
    }
    if (!rcvUser) {
        cout << R"({"success":false,"message":"Receiver not found"})";
        delete pm; return 0;
    }
    if (sndUser->username == rcvUser->username) {
        cout << R"({"success":false,"message":"Cannot send money to yourself"})";
        delete pm; return 0;
    }

    // calculateFee() called via base pointer  – runtime polymorphism
    double fee   = pm->calculateFee(amount);
    double total = amount + fee;

    if (sndUser->balance < total) {
        // Record failed transaction
        Transaction t(sndUser->username, rcvUser->username,
                      amount, fee, pm->getName(), "Failed");
        appendTransaction(t);

        cout << fixed << setprecision(2);
        cout << "{\"success\":false,"
             << "\"message\":\"Insufficient balance. Need \u20b9" << total
             << " but wallet has \u20b9" << sndUser->balance << "\","
             << "\"needed\":" << total << ","
             << "\"available\":" << sndUser->balance << "}";
        delete pm; return 0;
    }

    sndUser->deduct(total);
    rcvUser->deposit(amount);
    saveUsers(users);

    Transaction t(sndUser->username, rcvUser->username,
                  amount, fee, pm->getName(), "Success");
    appendTransaction(t);

    cout << fixed << setprecision(2);
    cout << "{\"success\":true,"
         << "\"message\":\"Transfer successful via " << pm->getName() << "\","
         << "\"amount\":"        << amount              << ","
         << "\"fee\":"           << fee                 << ","
         << "\"total\":"         << total               << ","
         << "\"senderBalance\":" << sndUser->balance    << ","
         << "\"method\":"        << jsonStr(pm->getName()) << ","
         << "\"processMsg\":"    << jsonStr(pm->processPayment()) << "}";

    delete pm;
    return 0;
}
