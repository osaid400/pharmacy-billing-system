# Pharmacy Inventory and Billing System (C Language)

A menu-driven console program written in C for managing a small pharmacy: medicine stock, customer bills, expiry and low stock alerts, and daily sales.

---

## Project Information

| Item | Details |
|------|---------|
| Course | Programming Fundamentals (Lab) |
| University | Sindh Madressatul Islam University (SMIU), Karachi |
| Language | C |
| Source file | `Pharmacy_Billing_System.c` |
| Platform | Windows (uses `cls` and `pause`) |

---

## Features

- Add, search, edit and delete medicines
- Update stock quantity
- View all medicines, sorted by price or expiry date
- Create bills with 5% GST, and 5% discount on a subtotal of Rs. 2000 or more
- Expired medicines are blocked from sale
- Alerts for expired, expiring soon (30 days) and low stock (below 10 units) medicines
- Today's sales report and history of previous days
- Data is saved in text files

---

## Programming Concepts Used

| Concept | Where it is used |
|---------|------------------|
| Data variables | Prices, quantities, dates and totals |
| Input / Output | `printf`, `scanf`, `fgets` |
| If-else | Menu options, validation, stock and expiry checks |
| Loops | Menu, searching, sorting and billing |
| Arrays | Medicine ID, name, price, quantity and expiry |
| File handling | `fopen`, `fscanf`, `fprintf`, `fgets`, `fclose` |

---

## How the Bill Is Calculated

1. **Subtotal** = sum of (price x quantity)
2. **Discount** = 5% of subtotal, if subtotal is Rs. 2000 or more
3. **GST** = 5% of (subtotal - discount)
4. **Grand total** = subtotal - discount + GST

---

## Program Flow

```
Start -> Enter today's date -> Load saved data
  -> Show menu -> Run selected option -> Save data
  -> Repeat until 0 (Save and Exit)
```

---

## Files

| File | Purpose |
|------|---------|
| `Pharmacy_Billing_System.c` | Source code |
| `medicines.txt` | Sample medicine data (ID, name, price, quantity, expiry) |
| `bills.txt` | Created by the program; one line per bill |
| `sales.txt` | Created by the program; today's sales |
| `sales_history.txt` | Created by the program; sales of previous days |

---

## How to Compile and Run (Windows)

```
gcc Pharmacy_Billing_System.c -o pharmacy
.\pharmacy
```

- Enter dates as `YYYYMMDD` (for example `20261225`).
- Enter medicine and customer names as one word.
- Run it from the project folder so it can find `medicines.txt`.

---

## Example Output

### 1. Main Menu

![Main Menu](images/01_main_menu.png)

### 2. View All Medicines (sorted by expiry)

![View All Medicines (sorted by expiry)](images/02_view_medicines.png)

### 3. Expiry and Low Stock Alerts

![Expiry and Low Stock Alerts](images/03_alerts.png)

### 4. Search Medicine by Name

![Search Medicine by Name](images/04_search.png)

### 5. Create Bill

![Create Bill](images/05_create_bill.png)

### 6. Final Bill

![Final Bill](images/06_bill.png)

### 7. Today's Sales Report

![Today's Sales Report](images/07_sales_report.png)

### 8. Sales History

![Sales History](images/08_sales_history.png)

---

## Limitations

- Stores up to 100 medicines, with 20 items per bill.
- Works only on Windows because of `cls` and `pause`.

## Possible Future Improvements

- Allow names with spaces
- Add password protection

---

## Author

- Muhammad Abdullah Farooq