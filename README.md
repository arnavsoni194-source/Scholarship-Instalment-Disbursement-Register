# Scholarship Instalment Disbursement Register

A menu-driven C++ application for maintaining a scholar register and tracking scholarship instalment payments, including partial payments and outstanding balances.

> **Project:** P191 · **Language:** C++ · **Interface:** Console

## Overview

The Scholarship Instalment Disbursement Register keeps scholar details and payment history in two plain-text files. It calculates paid and pending instalments from those records, provides individual and register-wide summaries, and reports the total amount still due.

The project is designed as a compact demonstration of object-oriented programming, file handling, arrays, input validation, and function overloading in C++.

## Features

- **Scholar records** — add scholars with an ID, name, instalment count, and instalment amount
- **Flexible disbursements** — record one instalment, clear all pending instalments, or enter a lump sum
- **Partial payment tracking** — accumulate multiple payments toward the same instalment
- **Payment status** — inspect paid, partly paid, and pending amounts, including the latest payment date
- **Register summary** — review payment totals and outstanding balances across scholars
- **Pending report** — see each outstanding instalment, each scholar's total due, and the overall amount due
- **Record removal** — delete a scholar and their payment entries after confirmation

## Contents

- [Getting started](#getting-started)
- [Using the program](#using-the-program)
- [Data files](#data-files)
- [Project structure](#project-structure)
- [Current limits](#current-limits)

## Getting started

### Requirements

- Windows
- MinGW-w64 or MinGW with `g++` available on your `PATH`
- The project source file, `student_instalment.cpp`

Check that the compiler is available in PowerShell:

```powershell
g++ --version
```

### Compile

Open a terminal in the folder containing `student_instalment.cpp`, then run:

```powershell
g++ -std=c++11 -Wall -Wextra -pedantic student_instalment.cpp -o student_instalment.exe
```

### Run

```powershell
.\student_instalment.exe
```

The program reads and writes `scholars.txt` and `instalments.txt` relative to its **current working directory**. Run it from the project folder so its data files stay alongside the project.

In VS Code, open the project folder and the C++ source file. Configure the C++ build task to compile the active file with `g++`, then use **Ctrl+F5** to build and run without debugging.

## Using the program

The console menu provides these actions:

| Option | Action |
| --- | --- |
| `1` | Add a scholar |
| `2` | Record a payment |
| `3` | View one scholar's instalment status |
| `4` | View the register summary |
| `5` | Print the pending instalment report |
| `6` | Delete a scholar and their payment records |
| `0` | Exit |

For a lump-sum payment, the amount is applied to the first pending instalment and then to subsequent pending instalments until the amount is used. Each payment entry is saved with the date entered in `DD-MM-YYYY` format.

## Data files

Both files are whitespace-separated text files. Keep them in the folder used to run the program.

### `scholars.txt`

One scholar per line:

```text
<student_id> <instalment_count> <amount_per_instalment> <full_name>
```

Example:

```text
101 4 5000 Asha Sharma
```

Names can contain spaces. The program supports up to **50 scholars** and **1–12 instalments per scholar**.

### `instalments.txt`

One payment entry per line:

```text
<student_id> <instalment_number> <amount_paid> <date>
```

Example:

```text
101 1 2500 06-12-2026
101 1 2500 08-12-2026
```

These two entries are combined when calculating the paid amount for instalment 1. A fully paid instalment is counted as paid; a payment below its instalment amount is shown as partial.

## Project structure

```text
oops_project/
├── student_instalment.cpp
├── scholars.txt       # Created/updated as scholar records are saved
└── instalments.txt    # Created/updated as payments are recorded
```

The data files are created or updated as records are added. Keep a backup before manually editing them or using the delete option.

## Current limits

- Up to 50 scholars are held in memory.
- Each scholar can have up to 12 instalments.
- Amounts are stored as whole-number values.
- Records use plain-text files and are read from the program's current working directory.
- The date is stored as entered; the program does not validate calendar dates.

---

**Author:** ARNAV SONI 
**Course / Batch:** CSAI/G-1  



