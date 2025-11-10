

## 🏦 ATM System (C++)

### 📘 Overview

A simple **ATM system** built in **C++** using **file handling**.
Users can log in with their **account number** and **PIN**, then perform basic banking operations.

---

### 🔹 Features

* 💸 Quick Withdraw (fixed amounts)
* 💰 Normal Withdraw (custom amount)
* 💵 Deposit
* 📊 Check Balance
* 🔐 Login / Logout
* 💾 Data saved in `Clients.txt`

---

### 🗂 Files

```
ATM/
├── main.cpp        # Main source code
├── Clients.txt     # Clients data file
└── README.md
```

Example line in `Clients.txt`:

```
A100#//#1234#//#John Doe#//#0550123456#//#2500.75
```

---

### ⚙️ How It Works

1. **Login** with account number + PIN.
2. Access main menu:
   `[1] Quick Withdraw  [2] Normal Withdraw  [3] Deposit  [4] Check Balance  [5] Logout`
3. All balance changes are saved immediately to file.

---

### 👨‍💻 Author

**Abdslame Kessouri**
Inspired by *Dr. Mohammed Abu-Hadhoud* – Programming Advices.
