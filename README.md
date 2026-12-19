# Supermarket Billing System (C)

A console-based supermarket billing and inventory application written in C.

## Features
- Cashier PIN login (`1234`)
- 50-product starter catalogue
- Display, search, add, update and delete products
- Multi-item customer bills
- 5% discount and 5% sales tax
- Automatic stock deduction after a completed bill
- Low-stock report
- Daily sales report
- Persistent inventory in `products.txt`
- Sales history in `sales.txt`

## Build with GCC
Open a terminal in this folder and run:

```bash
gcc -std=c11 -Wall -Wextra -pedantic main.c inventory.c billing.c reports.c input.c -o supermarket.exe
```

On Windows PowerShell, run:

```powershell
.\supermarket.exe
```

On Linux/macOS, run:

```bash
./supermarket
```

Keep `products.txt` and `sales.txt` in the same working directory as the executable so the program can read and write its data.

## Source files
- `main.c`: program entry point and menu
- `inventory.c/.h`: product catalogue and inventory operations
- `billing.c/.h`: cashier login, bill creation and sale recording
- `reports.c/.h`: low-stock and daily-sales reports
- `input.c`: safe input helper functions
- `common.h`: shared structures, constants and declarations
