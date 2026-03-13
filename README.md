# Student Record Management System 🎓

A console-based CRUD (Create, Read, Update, Delete) application built in C. I developed this project to strengthen my understanding of procedural programming, memory management, and persistent data storage using C's core file handling capabilities. 

All student records are safely stored in a binary `.dat` file, meaning the data persists even after the program is closed.

## Features
* **Interactive Menu:** Developed a console-based program to navigate and manage student records easily.
* **Core CRUD Operations:** Implemented features to add, view, search, and delete student records dynamically.
* **Persistent Storage:** Implemented file handling in C (`fread`, `fwrite`, `"ab"`, `"rb"`) to store and retrieve student data reliably.
* **Robust Error Handling:** Includes custom input buffer clearing to prevent standard `scanf` infinite loop bugs.

## Technologies Used
* **Language:** C 
* **Libraries:** `<stdio.h>`, `<stdlib.h>`, `<string.h>`
* **Storage:** Binary File I/O (`.dat` files)

## Compilation & Execution

1. **Clone the repository:**
   ```bash
   git clone [https://github.com/pushkarbiring/student-record-management-c.git](https://github.com/pushkarbiring/student-record-management-c.git)
   cd student-record-management-c
   ```

2. **Compile the code:**
   Make sure you have a C compiler (like GCC) installed, then run:
   ```bash
   gcc main.c -o student_manager
   ```

3. **Run the program:**
   * **On Linux/Mac:**
     ```bash
     ./student_manager
     ```
   * **On Windows:**
     ```bash
     student_manager.exe
     ```

## Project Output Preview

When you run the program, you are greeted with this interactive menu:

```text
=====================================
  Student Record Management System
=====================================
1. Add a New Student
2. View All Students
3. Search for a Student
4. Delete a Student Record
5. Exit
-------------------------------------
Enter your choice: 
```

Viewing the database displays a neatly formatted table:

```text
========================================================
Roll No    Name                 Course          Marks     
========================================================
101        Aarav Sharma         B.Tech CSE      85.50     
102        Sneha Patel          B.Tech CSE      92.00     
--------------------------------------------------------
Total Records: 2
```

## Support 💖

If you found this project helpful or just want to support a fellow developer's coding journey, I'd really appreciate it!

[![Buy Me A Coffee](https://img.shields.io/badge/Buy%20Me%20a%20Coffee-ffdd00?style=for-the-badge&logo=buy-me-a-coffee&logoColor=black)](https://www.buymeacoffee.com/mrpusu)

[![PayPal](https://img.shields.io/badge/PayPal-00457C?style=for-the-badge&logo=paypal&logoColor=white)](https://paypal.me/PushkarBiring)

Your support helps me continue building open-source projects and learning AI/ML. 🚀

⭐ If you like this project, consider giving it a star!
