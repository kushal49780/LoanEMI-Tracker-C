# Personal Loan & EMI Management System (`LoanEMI-Tracker-C`)

A lightweight Windows desktop application built using **C** and the **Windows API (Win32)** with local file persistence (`loans.txt`) for tracking personal loans, calculating monthly EMIs, and managing borrower records.

## Key Features
- **Automated EMI Calculation:** Computes exact Monthly EMI and Total Payable Amount using standard reducing-balance banking math (`math.h`).
- **Persistent Local Storage:** Automatically saves and loads all loan records from `loans.txt` using standard C File I/O (`fopen`, `fprintf`, `fgets`, `sscanf`).
- **Instant Search & Filter:** Filter loan entries dynamically by borrower or loan name.
- **Record Management:** Add new loans, delete selected entries, and clear input fields with a clean native Windows ListView GUI.

## Tech Stack
- **Language:** C (C99/C11)
- **GUI Framework:** Windows API (`windows.h`, `commctrl.h`)
- **Compiler:** GCC (MinGW-w64 / MSYS2)
- **Version Control:** Git & GitHub

## How to Compile & Run (Windows)
1. Clone the repository:
   ```bash
   git clone https://github.com/kushal49780/LoanEMI-Tracker-C.git
   cd LoanEMI-Tracker-C
   ```
2. Compile using GCC:
   ```bash
   gcc main.c -o LoanEMITracker.exe -mwindows -lcomctl32
   ```
3. Run the application:
   ```bash
   ./LoanEMITracker.exe
   ```
