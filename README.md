# 🏦 Banking System Console

## Intern Details
| Field | Details |
|-------|---------|
| **Intern ID** | CITS3437 |
| **Full Name** | Aditya Singla |
| **No. of Weeks** | 4 Weeks (3rd June - 1st July) |
| **Project Name** | Banking System Console |
| **Company** | CodTech IT Solutions |

---

## 📌 Project Scope
A console-based Banking System built in C language that allows users to manage bank accounts. The system supports creating accounts, depositing and withdrawing money, checking balances, and viewing account details. All data is saved to a file so it persists between program runs.

---

## ✅ Features
- Create New Bank Account
- Deposit Money
- Withdraw Money
- Check Account Balance
- View Account Details
- View All Accounts
- Delete Account
- Data saved using File Handling (accounts.dat)

---

## 🛠️ Technologies Used
- Language: C
- Concepts: Structs, File Handling, Arrays, Functions, Loops

---

## ▶️ How to Run

### Step 1 - Compile
```bash
gcc banking_system.c -o banking_system
```

### Step 2 - Run
```bash
./banking_system
```
On Windows:
```bash
banking_system.exe
```

---

## 📋 Sample Output
```
========================================
   WELCOME TO ADITYA'S BANKING SYSTEM   
========================================

========== MAIN MENU ==========
1. Create New Account
2. Deposit Money
3. Withdraw Money
4. Check Balance
5. View Account Details
6. View All Accounts
7. Delete Account
8. Exit
================================
```

---

## 📁 Project Structure
```
Banking-System-Console/
├── banking_system.c      # Main source code
├── accounts.dat          # Data file (auto-created)
├── screenshots/          # Output screenshots
└── README.md             # Project documentation
```

---

## 📝 Notes
- Minimum account opening balance: Rs. 500
- Minimum balance to maintain: Rs. 500
- Account numbers start from 1001
- Data is automatically saved after every transaction
