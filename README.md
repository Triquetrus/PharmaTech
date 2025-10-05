# 💊 PharmaTech — Pharmacy Management System (DSA Project)

A mini-project developed in **C language** using **Binary Search Tree (BST)** and other Data Structures to manage pharmacy inventory, billing, and daily sales.

---

## 🧩 Features

✅ Add, search, and update medicines using BST  
✅ Generate and print customer bills  
✅ Maintain daily sales record automatically  
✅ Persistent storage using text files  
✅ Modular, readable, and menu-driven design  
✅ Beautiful console UI with box-drawing characters  

---

## ⚙️ Core Data Structures Used

| Data Structure | Purpose |
|----------------|----------|
| **Binary Search Tree (BST)** | Stores and manages the entire inventory for fast searching, insertion, and deletion based on Item ID |
| **Queue (optional)** | Used to manage billing or customer order sequence |
| **Stack (optional)** | Used for storing recent transactions or undo operations |

> 🧠 **Main DSA Focus:** Efficient item management and retrieval using a **Binary Search Tree (BST)** implementation in C.

---

## 🗂️ Project Structure

pharmatech/
├─ src/
│ ├─ main.c # Main program and menu system
│ ├─ inventory.c # BST implementation (insert, search, delete, display)
│ ├─ billing.c # Billing logic and receipt printing
│ ├─ sales.c # Daily sales record management
│ ├─ utils.c # Helper functions and formatting
│ └─ pharmatech.h # Structure definitions and prototypes
│
├─ data/
│ ├─ inventory.txt # Saved inventory (BST data)
│ └─ sales.txt # Saved sales history
│
├─ Makefile # For easy compilation
├─ README.md # Documentation
└─ .gitignore # Ignore unnecessary files

## ⚙️ How It Works (Logic Summary)

Login System – Prompts username & password before accessing menu.

Menu System – Displays main options like add, search, billing, etc.

Inventory Management – All items are stored in BST nodes.

Billing – Customer items are billed, taxes added, and total calculated.

Sales Record – Each bill is recorded in sales.txt.

File I/O – BST data and sales are saved and reloaded from files.

## Sample Output

╔══════════════════════════════════════════════════════════╗
║      Welcome to PharmaTech - Pharmacy Management         ║
╚══════════════════════════════════════════════════════════╝

👤 Username: admin
🔒 Password: admin123
✅ Login successful!

────────────────────────────────────────────────────────────
╔══════════════════════════════════════════════════════════╗
║                    PharmaTech Home Menu                  ║
╚══════════════════════════════════════════════════════════╝
1️⃣  Add item
2️⃣  About item (search)
3️⃣  Generate bill
4️⃣  Item list
5️⃣  Daily sales
6️⃣  Delete item
7️⃣  Exit
💡  Enter choice: 2

🔍 Enter item name to search: Paracetamol
📄 Item Details:
╔══════════════════════════════════════════════════════════╗
║ ID      : 1001                                           ║
║ Name    : Paracetamol                                    ║
║ Details : Pain reliever                                  ║
║ Use     : Fever                                          ║
║ Price   : ₹50.00                                         ║
║ Expiry  : 31-12-2025                                     ║
║ Shelf   : A1                                             ║
║ Quantity: 100                                            ║
╚══════════════════════════════════════════════════════════╝

────────────────────────────────────────────────────────────
🧾 Generating Bill...

⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘
        🧾 PharmaTech - Main Store Bill
        Date/Time: 04-10-2025 15:12:44
        Customer: John Doe
⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘
ID     ✦ Name             ✦ Qty   GST%   Amount
⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘
1001   ✦ Paracetamol      ✦ 2     5.0    ₹105.00
⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘
Subtotal: ₹100.00
GST 5%:   ₹5.00
Total:    ₹105.00
⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘⫘
✅ Thank you for shopping with PharmaTech!
────────────────────────────────────────────────────────────

## 🧮 Time & Space Complexity Analysis

The main data structure used in this project is a Binary Search Tree (BST) to manage inventory items efficiently.

Operation	Average Case	Worst Case	Description
Insertion	O(log n)	O(n)	Each new item is placed in sorted order based on ID.
Search	O(log n)	O(n)	Used for searching an item by ID or name.
Deletion	O(log n)	O(n)	Removing an item reorganizes the tree structure.
Traversal (Display / List)	O(n)	O(n)	Used when displaying all inventory items.
🔹 Space Complexity

BST Storage: O(n) — each node stores one item record (ID, name, price, quantity, etc.)

Auxiliary Space: O(h) — where h is the height of the tree (for recursive calls during traversal/search)

⚙️ In a balanced BST, all major operations are approximately O(log n).
However, in an unbalanced BST (e.g., items inserted in sorted order), performance may degrade to O(n).
