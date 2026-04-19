// add_money.cpp – CGI endpoint: POST { username, amount }
#include "../paypal.h"

int main() {
    printHeaders();

    auto   params = parsePost();
    string uname  = params["username"];
    string amtStr = params["amount"];

    if (uname.empty() || amtStr.empty()) {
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
    if (amount > 1000000) {
        cout << R"({"success":false,"message":"Amount exceeds maximum limit of ₹10,00,000"})";
        return 0;
    }

    auto  users = loadUsers();
    User* user  = findUser(users, uname);

    if (!user) {
        cout << R"({"success":false,"message":"User not found"})";
        return 0;
    }

    user->deposit(amount);
    saveUsers(users);

    cout << fixed << setprecision(2);
    cout << "{\"success\":true,"
         << "\"message\":\"Added \u20b9" << amount << " to " << user->username << " successfully\","
         << "\"newBalance\":" << user->balance << ","
         << "\"username\":" << jsonStr(user->username) << "}";
    return 0;
}
