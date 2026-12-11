# Library Late Fee Waiver System

A C++ console application that manages late fee waiver requests at a library help desk. It supports multiple waiver categories, applies category-specific waiver rules, and maintains a running grand total of all processed requests.

## Features

- **Three waiver categories:**
  - **Medical Waiver** — full waiver of the late fee, capped at a maximum of 500.0
  - **Festival Waiver** — 50% of the late fee, capped at 500.0
  - **Member Waiver** — 25% of the late fee, capped at 500.0
- **Polymorphic design:** a base `Waiver` class with virtual `amount()` overridden by each category
- **Grand totals:** `LibraryDesk` accumulates total late fees, total waivers, and final payable amounts across all requests
- **Input validation:** rejects invalid request counts, waiver type choices, and negative late fees
- **Memory safe:** each dynamically allocated request is deleted after evaluation

## Class Structure

```
Waiver (abstract base)
├── lateFee, reason, maxWaiver (const, 500.0)
├── virtual double amount()
├── getLateFee(), getReason()
└── virtual ~Waiver()
    ├── MedicalWaiver   → amount() = min(lateFee, 500.0)
    ├── FestivalWaiver  → amount() = min(lateFee × 0.50, 500.0)
    └── MemberWaiver    → amount() = min(lateFee × 0.25, 500.0)

LibraryDesk
├── evaluateRequest(Waiver*)   — prints decision, updates totals
└── printGrandTotal()          — prints accumulated summary
```

## Requirements

- A C++11 (or later) compatible compiler (g++, clang++, or MSVC)

## Compilation

```bash
g++ -o waiver main.cpp
```

Or with any other compiler:

```bash
clang++ -std=c++11 -o waiver main.cpp
```

## Usage

Run the executable and follow the prompts:

```bash
./waiver
```

1. Enter the number of waiver requests (1–100).
2. For each request:
   - Choose the waiver type (1 = Medical, 2 = Festival, 3 = Member)
   - Enter the late fee amount (must be ≥ 0)
   - Enter the reason for the request
3. The program prints each decision and finishes with a grand-total summary.

## Example Run

```
Enter number of waiver requests: 3

--- Request 1 ---
Select Waiver Type (1. Medical, 2. Festival, 3. Member): 1
Enter Late Fee: 1200
Enter Reason: Hospital stay

--- Request 2 ---
Select Waiver Type (1. Medical, 2. Festival, 3. Member): 2
Enter Late Fee: 300
Enter Reason: Diwali holidays

--- Request 3 ---
Select Waiver Type (1. Medical, 2. Festival, 3. Member): 3
Enter Late Fee: 800
Enter Reason: Long-time member

=== Library Late Fee Waiver Decisions ===
Reason        : Hospital stay
Late Fee      : 1200
Waiver        : 500
Total Payable : 700
-----------------------------------
Reason        : Diwali holidays
Late Fee      : 300
Waiver        : 150
Total Payable : 150
-----------------------------------
Reason        : Long-time member
Late Fee      : 800
Waiver        : 200
Total Payable : 600
-----------------------------------
=== GRAND TOTAL (ALL REQUESTS) ===
Total Late Fee      : 2300
Total Waiver        : 850
Final Total Payable : 1450
```

## Key Design Points

- `maxWaiver` is declared `const` in the base class so every category shares the same cap.
- Each derived class implements `amount()` differently, demonstrating runtime polymorphism through base-class pointers.
- All input loops use `cin.clear()` and `cin.ignore()` to recover from invalid entries.
- Requests are stored in an array of `Waiver*` and freed after evaluation.
