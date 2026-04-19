// delete_user.cpp – CGI endpoint: POST { username }
#include "../paypal.h"

int main() {
    printHeaders();

    auto params  = parsePost();
    string uname = params["username"];

    if (uname.empty()) {
        cout << R"({"success":false,"message":"Username is required"})";
        return 0;
    }

    auto users = loadUsers();
    auto it    = find_if(users.begin(), users.end(), [&](const User& u) {
        string a = u.username, b = uname;
        transform(a.begin(), a.end(), a.begin(), ::tolower);
        transform(b.begin(), b.end(), b.begin(), ::tolower);
        return a == b;
    });

    if (it == users.end()) {
        cout << R"({"success":false,"message":"User not found"})";
        return 0;
    }

    string deletedName = it->username;
    users.erase(it);
    saveUsers(users);

    cout << "{\"success\":true,\"message\":\"User '" << deletedName << "' deleted successfully\"}";
    return 0;
}
