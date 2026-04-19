╔══════════════════════════════════════════════════════╗
║         Mini PayPal Web  –  README                  ║
║         C++ CGI Backend + HTML/CSS/JS Frontend      ║
╚══════════════════════════════════════════════════════╝

Register Number : 25BYB10186
Subject         : Object Oriented Programming (C++)
Project         : Mini PayPal Simulation – Web Version

━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━

 PROJECT STRUCTURE
━━━━━━━━━━━━━━━━━━
mini-paypal-web/
├── paypal.h                  ← Shared C++ header (all OOP classes)
├── index.html                ← Landing page
├── register.html             ← Create user
├── dashboard.html            ← Add money + Send money
├── users.html                ← All users & balances
├── transactions.html         ← Transaction history
├── style.css                 ← Shared stylesheet
├── setup.sh                  ← Build & run script
│
├── cgi-bin/
│   ├── create_user.cpp       ← POST: create a user
│   ├── add_money.cpp         ← POST: deposit to wallet
│   ├── send_money.cpp        ← POST: transfer money
│   ├── get_users.cpp         ← GET:  all users JSON
│   ├── get_transactions.cpp  ← GET:  history JSON
│   │
│   └── data/
│       ├── users.txt         ← Persistent user data
│       └── transactions.txt  ← Persistent transaction log

━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━

 HOW TO RUN
━━━━━━━━━━━━
Step 1: Open a terminal in this folder.

Step 2: Run the setup script:
        chmod +x setup.sh
        ./setup.sh

  This will:
  - Compile all 5 C++ CGI files with g++ -std=c++17
  - Create the data/ directory
  - Start Python's CGI HTTP server on port 8080

Step 3: Open your browser:
        http://localhost:8080

  OR open index.html directly.

━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━

 MANUAL COMPILATION (if setup.sh doesn't work)
━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━
From the project root:

  mkdir -p cgi-bin/data
  touch cgi-bin/data/users.txt cgi-bin/data/transactions.txt

  g++ -std=c++17 -o cgi-bin/create_user.cgi     cgi-bin/create_user.cpp
  g++ -std=c++17 -o cgi-bin/add_money.cgi       cgi-bin/add_money.cpp
  g++ -std=c++17 -o cgi-bin/send_money.cgi      cgi-bin/send_money.cpp
  g++ -std=c++17 -o cgi-bin/get_users.cgi       cgi-bin/get_users.cpp
  g++ -std=c++17 -o cgi-bin/get_transactions.cgi cgi-bin/get_transactions.cpp

  chmod +x cgi-bin/*.cgi
  python3 -m http.server --cgi 8080

━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━

 OOP CONCEPTS USED
━━━━━━━━━━━━━━━━━━
Concept              | Where in code
─────────────────────┼─────────────────────────────────────────
Abstract Class       | PaymentMethod (paypal.h) – pure virtuals
Inheritance          | CreditCard, UPI, Crypto extend PaymentMethod
Polymorphism         | pm->calculateFee() via base pointer (send_money.cpp)
Encapsulation        | User::deposit(), User::deduct() guard balance
Static Variables     | Transaction::totalTransactions, ::totalRevenue
Operator Overloading | operator<< for User and Transaction serialization
Friend Functions     | friend ostream& operator<< in User and Transaction
Copy Constructor     | User(const User& other) explicitly defined
File I/O             | ofstream/ifstream for users.txt, transactions.txt

━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━

 PAGES
━━━━━━
/               → index.html       Landing page with OOP overview
/register.html  → Create new user
/dashboard.html → Add money + Send money with live fee preview
/users.html     → All users, balances, leaderboard
/transactions.html → Full history with filters by method/status

━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━

 CGI ENDPOINTS
━━━━━━━━━━━━━━
POST /cgi-bin/create_user.cgi     body: username
POST /cgi-bin/add_money.cgi       body: username, amount
POST /cgi-bin/send_money.cgi      body: sender, receiver, amount, method
GET  /cgi-bin/get_users.cgi       returns: JSON array of users
GET  /cgi-bin/get_transactions.cgi returns: JSON array of transactions

━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━

 PAYMENT FEES
━━━━━━━━━━━━━
Method        | Fee
──────────────┼────────
Credit Card   | 2.0%
UPI           | 0.0%
Crypto        | 1.5%

━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━

 NOTE ON DATA PATH
━━━━━━━━━━━━━━━━━━
The C++ CGI files read/write to "data/users.txt" relative to
their working directory. Python's CGI server sets the CWD to
the cgi-bin/ folder, so files are stored at cgi-bin/data/.

If you use Apache instead, the CWD may differ — in that case
change USERS_FILE and TRANS_FILE in paypal.h accordingly.

━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━
