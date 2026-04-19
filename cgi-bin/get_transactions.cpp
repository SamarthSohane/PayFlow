// get_transactions.cpp – CGI endpoint: GET – returns transaction history as JSON
#include "../paypal.h"

int main() {
    printHeaders();

    auto txns = loadTransactions();

    // Aggregate stats
    double totalRevenue  = 0.0;
    double totalVolume   = 0.0;
    int    successCount  = 0;
    int    failedCount   = 0;

    for (const auto& t : txns) {
        if (t.status == "Success") {
            totalRevenue += t.fee;
            totalVolume  += t.amount;
            successCount++;
        } else {
            failedCount++;
        }
    }

    cout << fixed << setprecision(2);
    cout << "{\"transactions\":[";
    for (size_t i = 0; i < txns.size(); i++) {
        if (i > 0) cout << ",";
        const auto& t = txns[i];
        cout << "{"
             << "\"sender\":"   << jsonStr(t.sender)   << ","
             << "\"receiver\":" << jsonStr(t.receiver) << ","
             << "\"amount\":"   << t.amount            << ","
             << "\"fee\":"      << t.fee               << ","
             << "\"method\":"   << jsonStr(t.method)   << ","
             << "\"status\":"   << jsonStr(t.status)
             << "}";
    }
    cout << "],"
         << "\"total\":"        << txns.size()    << ","
         << "\"successful\":"   << successCount   << ","
         << "\"failed\":"       << failedCount    << ","
         << "\"totalRevenue\":" << totalRevenue   << ","
         << "\"totalVolume\":"  << totalVolume
         << "}";
    return 0;
}
