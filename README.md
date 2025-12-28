# Match-Making System (C++ | DSA Project)

## 📖 Overview
The Match-Making System is a console-based application written in C++ that simulates a real-world profile matching platform.  
It allows users to create profiles, generate secure passwords, send and receive match requests, and discover compatible profiles using defined matching criteria.

This project is built to demonstrate the practical implementation of **Data Structures and Algorithms (DSA)** in a real-life inspired scenario.

---

## 🎯 Features
- Create and manage user profiles
- Secure password generation and verification
- Send and receive match requests
- Accept or reject match requests
- Discover compatible users
- Match scoring based on user preferences
- View filtered user lists
- Menu-driven interactive interface

---

## 🧱 Data Structures Used
| Data Structure | Purpose |
|---------------|--------|
| `vector<User>` | Store all user profiles |
| `queue<pair<int,int>>` | Manage incoming match requests |
| `unordered_map<int, set<int>>` | Store user matches |
| `stack<int>` | Track recent profile visits |
| `set<int>` | Prevent duplicate matches |

---

## ⚙️ Matching Logic
Users are matched based on:
- Age compatibility
- Gender preference
- Education level
- Shared interests
- Profile completeness

Each factor contributes to a **match score**, and users with higher scores are suggested as better matches.

---

## 🧠 Algorithms Used
- Linear search for profile discovery
- Conditional scoring algorithm for compatibility
- Queue-based request handling (FIFO)
- Hashing for fast match lookup

---

## ⏱ Time Complexity (Key Operations)
| Operation | Complexity |
|---------|------------|
| Add user | O(1) |
| Search users | O(n) |
| Send request | O(1) |
| Accept request | O(1) |
| Match lookup | O(1) average |

---

## 🛠️ Technologies
- Language: **C++**
- Compiler: GCC / MinGW
- Concepts: DSA, OOP Basics, STL

---

## ▶️ How to Run
1. Clone the repository:
   ```bash
   git clone https://github.com/your-username/Match-Making-System.git
Compile the code:

bash
Copy code
g++ mms4.cpp -o matchmaker
Run the program:

bash
Copy code
./matchmaker
📁 Project Structure
bash
Copy code
Match-Making-System/
│
├── mms4.cpp        # Main source code
├── mms.4.exe       # Executable file
├── mms.4.html      # Output/Documentation
└── README.md
🎓 Academic Use
This project is suitable for:

Data Structures course projects

Viva and presentations

Learning STL and logic building

Understanding real-life use of queues, stacks, and hash maps

👤 Author
M. Rafay Bukhari
BS Computer Science
COMSATS University Lahore