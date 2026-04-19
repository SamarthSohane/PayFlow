// create_user.cpp – CGI endpoint: POST { username }
#include "../paypal.h"

int main() {
    printHeaders();

    auto params   = parsePost();
    string uname  = params["username"];

    // Trim whitespace
    uname.erase(remove_if(uname.begin(), uname.end(), ::isspace), uname.end());

    if (uname.empty()) {
        cout << R"({"success":false,"message":"Username is required"})";
        return 0;
    }
    if (uname.size() < 3) {
        cout << R"({"success":false,"message":"Username must be at least 3 characters"})";
        return 0;
    }

    auto users = loadUsers();

    if (findUser(users, uname)) {
        cout << R"({"success":false,"message":"User ')" << uname << R"(' already exists"})";
        return 0;
    }

    users.emplace_back(uname, 0.0);
    saveUsers(users);

    cout << R"({"success":true,"message":"User ')" << uname << R"(' created successfully","username":")" << uname << R"("})";
    return 0;
}
