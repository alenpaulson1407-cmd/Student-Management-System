# 📚 Student Management System — C++

A console-based **Student Management System** built in **C++** that efficiently manages student records using **file handling** and a **menu-driven interface**.

---

## ✨ Features

| Feature | Description |
|---|---|
| ➕ Add Student | Add a new student with auto-assigned ID |
| 📋 Display All | View all student records in a formatted table |
| 🔍 Search | Find a student by their ID |
| ✏️ Update | Edit any field of an existing record |
| 🗑️ Delete | Remove a student record with confirmation |
| 📊 Statistics | View average, highest, and lowest CGPA |
| 💾 Persistent Storage | All data is saved to `students.dat` using file handling |

---

## 🛠️ Tech Stack

- **Language:** C++ (Standard: C++11 or above)
- **Concepts:** File I/O, Structs, Vectors, STL Algorithms, Menu-driven design

---

## 🚀 How to Compile & Run

### Linux / macOS
```bash
g++ -std=c++11 student_management.cpp -o student_management
./student_management
```

### Windows (MinGW / Command Prompt)
```bash
g++ -std=c++11 student_management.cpp -o student_management.exe
student_management.exe
```

---

## 📂 Project Structure

```
StudentManagementSystem/
├── student_management.cpp   # Main source file
├── students.dat             # Auto-generated data file (after first run)
└── README.md
```

---

## 🖥️ Menu Overview

```
╔══════════════════════════════════════════╗
║       STUDENT MANAGEMENT SYSTEM          ║
║          C++ | File Handling             ║
╠══════════════════════════════════════════╣
║                                          ║
║   1.  Add Student                        ║
║   2.  Display All Students               ║
║   3.  Search Student by ID               ║
║   4.  Update Student Record              ║
║   5.  Delete Student Record              ║
║   6.  View Statistics                    ║
║   0.  Exit                               ║
║                                          ║
╚══════════════════════════════════════════╝
```

---

## 📝 Data Storage Format

Records are stored in `students.dat` in pipe-delimited format:

```
1|Alen A Paulson|ECE|8.75|9876543210
2|John Doe|CSE|7.50|9123456789
```

---

## 🧠 Concepts Demonstrated

- `struct` for grouping student data
- `fstream` for reading and writing persistent data
- `vector<Student>` for in-memory data management
- STL `find_if`, `algorithm` for searching and deleting
- Input validation for CGPA and phone number fields
- Modular function design for each menu operation

---

## 👨‍💻 Author

**Alen A Paulson**  
Electronics and Communication Engineering  
Sri Krishna College of Engineering and Technology

---

## 📄 License

This project is open source and available under the [MIT License](LICENSE).
