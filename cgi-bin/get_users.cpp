// get_users.cpp – CGI endpoint: GET – returns all users as JSON
#include "../paypal.h"

int main() {
    printHeaders();

    auto users = loadUsers();

    // Calculate total wallet value across all users
    double totalWalletValue = 0.0;
    for (const auto& u : users) totalWalletValue += u.balance;

    cout << fixed << setprecision(2);
    cout << "{\"users\":[";
    for (size_t i = 0; i < users.size(); i++) {
        if (i > 0) cout << ",";
        cout << "{"
             << "\"username\":" << jsonStr(users[i].username) << ","
             << "\"balance\":"  << users[i].balance
             << "}";
    }
    cout << "],"
         << "\"count\":"            << users.size()     << ","
         << "\"totalWalletValue\":" << totalWalletValue
         << "}";
    return 0;
}
