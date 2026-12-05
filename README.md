# Student Management System

## 📌 Project Overview

Student Management System is a C-based console application used to manage student records. It allows users to add student details and view stored records using file handling.

## 🚀 Features

- Add student details
- View student records
- Store data permanently using file handling
- Menu-driven console interface

## 🛠️ Technologies Used

- C Programming
- Structures
- File Handling
- Functions

## 📂 Project Structure

```
Student-Management-System/
├── main.c          # menu, add and view records
├── students.txt    # saved records (roll name marks)
└── README.md
```

## ⚙️ Build and Run

Requires GCC (MinGW on Windows).

**Windows**
```
gcc -Wall -o StudentManagement.exe main.c
StudentManagement.exe
```

**Linux / macOS**
```
gcc -Wall -o student-management main.c
./student-management
```

## ✅ Input Handling

- Invalid menu or roll-number input is rejected and re-prompted
- Marks must be between 0 and 100
- Names are limited to 49 characters (one word) to prevent buffer overflow
- File errors are reported instead of crashing
