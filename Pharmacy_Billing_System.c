#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX 100 
#define LOW_STOCK 10
#define SOON_DAYS 30

int main()
{
    int id[MAX], qty[MAX], expiry[MAX], idx[MAX];
    char name[MAX][30];
    float price[MAX];
    int count = 0;

    int bill_pos[20], bill_qty[20];
    float bill_amount[20];

    int sales_date = 0, sales_bills = 0, sales_items = 0;
    float sales_income = 0;

    float discount_rate = 5, gst_rate = 5, discount_limit = 2000;
    float subtotal, discount, gst, grand, new_price;

    int today, t_year, t_month, t_day, soon_limit;
    int choice, i, j, k, pos, found, dim, r, ch, swap;
    int new_id, add_qty, want_qty, item_count, units;
    int new_expiry, ey, em, ed, y, m, d;
    int sub, sort_choice;
    char customer[30], sure, key[30], low[30], line[120];
    FILE *fp;

    system("cls");
    printf("+=========================================================================+\n");
    printf("|                  PHARMACY INVENTORY AND BILLING SYSTEM                  |\n");
    printf("+=========================================================================+\n");
    printf("\n");

    do
    {
        printf(" Today's date (YYYYMMDD)  : ");
        while ((r = scanf("%d", &today)) != 1)
        {
            if (r == EOF) return 0;
            while ((ch = getchar()) != '\n' && ch != EOF);
            printf(" Invalid input. Enter a number: ");
        }
        t_year = today / 10000;
        t_month = today / 100 % 100;
        t_day = today % 100;
        found = 0;
        if (t_year < 2000 || t_year > 2100 || t_month < 1 || t_month > 12 || t_day < 1)
        {
            found = 1;
        }
        else
        {
            dim = 31;
            if (t_month == 4 || t_month == 6 || t_month == 9 || t_month == 11)
            {
                dim = 30;
            }
            else if (t_month == 2)
            {
                dim = 28;
                if ((t_year % 4 == 0 && t_year % 100 != 0) || t_year % 400 == 0)
                {
                    dim = 29;
                }
            }
            if (t_day > dim)
            {
                found = 1;
            }
        }
        if (found == 1)
        {
            printf(" Invalid date. Example: 20261127\n");
        }
    } while (found == 1);

    y = t_year;
    m = t_month;
    d = t_day;
    for (i = 0; i < SOON_DAYS; i++)
    {
        dim = 31;
        if (m == 4 || m == 6 || m == 9 || m == 11)
        {
            dim = 30;
        }
        else if (m == 2)
        {
            dim = 28;
            if ((y % 4 == 0 && y % 100 != 0) || y % 400 == 0)
            {
                dim = 29;
            }
        }
        d++;
        if (d > dim)
        {
            d = 1;
            m++;
            if (m > 12)
            {
                m = 1;
                y++;
            }
        }
    }
    soon_limit = y * 10000 + m * 100 + d;

    fp = fopen("medicines.txt", "r");
    if (fp != NULL)
    {
        while (count < MAX && fscanf(fp, "%d %29s %f %d %d", &id[count], name[count], &price[count], &qty[count], &expiry[count]) == 5)
        {
            count++;
        }
        fclose(fp);
    }

    fp = fopen("sales.txt", "r");
    if (fp != NULL)
    {
        if (fscanf(fp, "%d %d %d %f", &sales_date, &sales_bills, &sales_items, &sales_income) != 4)
        {
            sales_date = 0;
            sales_bills = 0;
            sales_items = 0;
            sales_income = 0;
        }
        fclose(fp);
    }
    if (sales_date != today)
    {
        if (sales_bills > 0)
        {
            fp = fopen("sales_history.txt", "a");
            if (fp != NULL)
            {
                fprintf(fp, "%04d-%02d-%02d | Bills: %d | Units: %d | Income: Rs. %.2f\n", sales_date / 10000, sales_date / 100 % 100, sales_date % 100, sales_bills, sales_items, sales_income);
                fclose(fp);
            }
        }
        sales_date = today;
        sales_bills = 0;
        sales_items = 0;
        sales_income = 0;
    }

    do
    {
        system("cls");
        printf("+=========================================================================+\n");
        printf("|                  PHARMACY INVENTORY AND BILLING SYSTEM                  |\n");
        printf("+=========================================================================+\n");
        printf("|                            Date: %04d-%02d-%02d                             |\n", t_year, t_month, t_day);
        printf("+=========================================================================+\n");
        printf("|                                                                         |\n");
        printf("|   1.  Add Medicine                                                      |\n");
        printf("|   2.  Update Stock                                                      |\n");
        printf("|   3.  Search Medicine (by ID or Name)                                   |\n");
        printf("|   4.  View All Medicines (with sorting)                                 |\n");
        printf("|   5.  Delete Medicine                                                   |\n");
        printf("|   6.  Create Bill                                                       |\n");
        printf("|   7.  Alerts (Expiry and Low Stock)                                     |\n");
        printf("|   8.  Today's Sales Report                                              |\n");
        printf("|   9.  Edit Medicine (Price / Expiry)                                    |\n");
        printf("|  10.  Sales History (previous days)                                     |\n");
        printf("|   0.  Save and Exit                                                     |\n");
        printf("|                                                                         |\n");
        printf("+=========================================================================+\n");
        printf(" Enter your choice : ");
        while ((r = scanf("%d", &choice)) != 1)
        {
            if (r == EOF) return 0;
            while ((ch = getchar()) != '\n' && ch != EOF);
            printf(" Invalid input. Enter a number: ");
        }
        system("cls");

        if (choice == 1)
        {
            printf("+=========================================================================+\n");
            printf("|                               ADD MEDICINE                              |\n");
            printf("+=========================================================================+\n");
            printf("\n");
            if (count >= MAX)
            {
                printf(" Store is full. Cannot add more medicines.\n");
            }
            else
            {
                do
                {
                    printf(" Medicine ID (number)     : ");
                    while ((r = scanf("%d", &new_id)) != 1)
                    {
                        if (r == EOF) return 0;
                        while ((ch = getchar()) != '\n' && ch != EOF);
                        printf(" Invalid input. Enter a number: ");
                    }
                    found = 0;
                    for (i = 0; i < count; i++)
                    {
                        if (id[i] == new_id)
                        {
                            found = 1;
                        }
                    }
                    if (found == 1)
                    {
                        printf(" ID already exists. Try again.\n");
                    }
                    else if (new_id <= 0)
                    {
                        found = 1;
                        printf(" ID must be greater than 0.\n");
                    }
                } while (found == 1);

                printf(" Medicine name (one word) : ");
                scanf("%29s", name[count]);

                do
                {
                    printf(" Price per unit (Rs.)     : ");
                    while ((r = scanf("%f", &price[count])) != 1)
                    {
                        if (r == EOF) return 0;
                        while ((ch = getchar()) != '\n' && ch != EOF);
                        printf(" Invalid input. Enter a number: ");
                    }
                } while (price[count] <= 0);

                do
                {
                    printf(" Quantity in stock        : ");
                    while ((r = scanf("%d", &qty[count])) != 1)
                    {
                        if (r == EOF) return 0;
                        while ((ch = getchar()) != '\n' && ch != EOF);
                        printf(" Invalid input. Enter a number: ");
                    }
                } while (qty[count] < 0);

                do
                {
                    printf(" Expiry date (YYYYMMDD)   : ");
                    while ((r = scanf("%d", &new_expiry)) != 1)
                    {
                        if (r == EOF) return 0;
                        while ((ch = getchar()) != '\n' && ch != EOF);
                        printf(" Invalid input. Enter a number: ");
                    }
                    ey = new_expiry / 10000;
                    em = new_expiry / 100 % 100;
                    ed = new_expiry % 100;
                    found = 0;
                    if (ey < 2000 || ey > 2100 || em < 1 || em > 12 || ed < 1)
                    {
                        found = 1;
                    }
                    else
                    {
                        dim = 31;
                        if (em == 4 || em == 6 || em == 9 || em == 11)
                        {
                            dim = 30;
                        }
                        else if (em == 2)
                        {
                            dim = 28;
                            if ((ey % 4 == 0 && ey % 100 != 0) || ey % 400 == 0)
                            {
                                dim = 29;
                            }
                        }
                        if (ed > dim)
                        {
                            found = 1;
                        }
                    }
                    if (found == 1)
                    {
                        printf(" Invalid date. Example: 20271231\n");
                    }
                } while (found == 1);
                expiry[count] = new_expiry;

                id[count] = new_id;
                count++;
                printf("\n Medicine added successfully.\n");
            }
        }
        else if (choice == 2)
        {
            printf("+=========================================================================+\n");
            printf("|                               UPDATE STOCK                              |\n");
            printf("+=========================================================================+\n");
            printf("\n");
            printf(" Medicine ID              : ");
            while ((r = scanf("%d", &new_id)) != 1)
            {
                if (r == EOF) return 0;
                while ((ch = getchar()) != '\n' && ch != EOF);
                printf(" Invalid input. Enter a number: ");
            }
            pos = -1;
            for (i = 0; i < count; i++)
            {
                if (id[i] == new_id)
                {
                    pos = i;
                }
            }
            if (pos == -1)
            {
                printf("\n Medicine not found.\n");
            }
            else
            {
                printf(" Medicine                 : %s\n", name[pos]);
                printf(" Current stock            : %d\n", qty[pos]);
                do
                {
                    printf(" Quantity to add          : ");
                    while ((r = scanf("%d", &add_qty)) != 1)
                    {
                        if (r == EOF) return 0;
                        while ((ch = getchar()) != '\n' && ch != EOF);
                        printf(" Invalid input. Enter a number: ");
                    }
                } while (add_qty <= 0);
                qty[pos] = qty[pos] + add_qty;
                printf("\n Stock updated. New stock of %s is %d.\n", name[pos], qty[pos]);
            }
        }
        else if (choice == 3)
        {
            printf("+=========================================================================+\n");
            printf("|                             SEARCH MEDICINE                             |\n");
            printf("+=========================================================================+\n");
            printf("\n");
            printf(" 1. Search by ID\n");
            printf(" 2. Search by Name\n");
            printf(" Your choice              : ");
            while ((r = scanf("%d", &sub)) != 1)
            {
                if (r == EOF) return 0;
                while ((ch = getchar()) != '\n' && ch != EOF);
                printf(" Invalid input. Enter a number: ");
            }
            printf("\n");

            if (sub == 1)
            {
                printf(" Medicine ID              : ");
                while ((r = scanf("%d", &new_id)) != 1)
                {
                    if (r == EOF) return 0;
                    while ((ch = getchar()) != '\n' && ch != EOF);
                    printf(" Invalid input. Enter a number: ");
                }
                pos = -1;
                for (i = 0; i < count; i++)
                {
                    if (id[i] == new_id)
                    {
                        pos = i;
                    }
                }
                if (pos == -1)
                {
                    printf("\n Medicine not found.\n");
                }
                else
                {
                    printf("\n ------------------------------------\n");
                    printf("  ID      : %d\n", id[pos]);
                    printf("  Name    : %s\n", name[pos]);
                    printf("  Price   : Rs. %.2f\n", price[pos]);
                    printf("  Stock   : %d\n", qty[pos]);
                    printf("  Expiry  : %04d-%02d-%02d\n", expiry[pos] / 10000, expiry[pos] / 100 % 100, expiry[pos] % 100);
                    printf("  Status  : ");
                    if (expiry[pos] < today)
                    {
                        printf("EXPIRED (cannot be sold)\n");
                    }
                    else if (expiry[pos] <= soon_limit)
                    {
                        printf("EXPIRING SOON\n");
                    }
                    else if (qty[pos] < LOW_STOCK)
                    {
                        printf("LOW STOCK\n");
                    }
                    else
                    {
                        printf("OK\n");
                    }
                    printf(" ------------------------------------\n");
                }
            }
            else if (sub == 2)
            {
                printf(" Name (or part of name)   : ");
                scanf("%29s", key);
                for (i = 0; key[i] != '\0'; i++)
                {
                    key[i] = tolower((unsigned char)key[i]);
                }
                found = 0;
                printf("\n");
                printf("+------+------------------+----------+-------+------------+---------------+\n");
                printf("|  ID  | Name             |  Price   |  Qty  |   Expiry   | Status        |\n");
                printf("+------+------------------+----------+-------+------------+---------------+\n");
                for (i = 0; i < count; i++)
                {
                    strcpy(low, name[i]);
                    for (j = 0; low[j] != '\0'; j++)
                    {
                        low[j] = tolower((unsigned char)low[j]);
                    }
                    if (strstr(low, key) != NULL)
                    {
                        found++;
                        printf("| %-4d | %-16.16s | %8.2f | %5d | %04d-%02d-%02d | ", id[i], name[i], price[i], qty[i], expiry[i] / 10000, expiry[i] / 100 % 100, expiry[i] % 100);
                        if (expiry[i] < today)
                        {
                            printf("%-13s |\n", "EXPIRED");
                        }
                        else if (expiry[i] <= soon_limit)
                        {
                            printf("%-13s |\n", "EXPIRING SOON");
                        }
                        else if (qty[i] < LOW_STOCK)
                        {
                            printf("%-13s |\n", "LOW STOCK");
                        }
                        else
                        {
                            printf("%-13s |\n", "OK");
                        }
                    }
                }
                printf("+------+------------------+----------+-------+------------+---------------+\n");
                if (found == 0)
                {
                    printf(" No medicine matched \"%s\".\n", key);
                }
                else
                {
                    printf(" Matches found : %d\n", found);
                }
            }
            else
            {
                printf(" Invalid choice.\n");
            }
        }
        else if (choice == 4)
        {
            printf("+=========================================================================+\n");
            printf("|                              ALL MEDICINES                              |\n");
            printf("+=========================================================================+\n");
            printf("\n");
            if (count == 0)
            {
                printf(" No medicines in stock. Use option 1 to add one.\n");
            }
            else
            {
                printf(" Sort by:\n");
                printf("   1. As entered (default)\n");
                printf("   2. Price (low to high)\n");
                printf("   3. Expiry date (earliest first)\n");
                printf(" Your choice              : ");
                while ((r = scanf("%d", &sort_choice)) != 1)
                {
                    if (r == EOF) return 0;
                    while ((ch = getchar()) != '\n' && ch != EOF);
                    printf(" Invalid input. Enter a number: ");
                }

                for (i = 0; i < count; i++)
                {
                    idx[i] = i;
                }
                for (i = 0; i < count - 1; i++)
                {
                    for (j = 0; j < count - 1 - i; j++)
                    {
                        swap = 0;
                        if (sort_choice == 2 && price[idx[j]] > price[idx[j + 1]])
                        {
                            swap = 1;
                        }
                        else if (sort_choice == 3 && expiry[idx[j]] > expiry[idx[j + 1]])
                        {
                            swap = 1;
                        }
                        if (swap == 1)
                        {
                            k = idx[j];
                            idx[j] = idx[j + 1];
                            idx[j + 1] = k;
                        }
                    }
                }

                printf("\n");
                printf("+------+------------------+----------+-------+------------+---------------+\n");
                printf("|  ID  | Name             |  Price   |  Qty  |   Expiry   | Status        |\n");
                printf("+------+------------------+----------+-------+------------+---------------+\n");
                for (i = 0; i < count; i++)
                {
                    pos = idx[i];
                    printf("| %-4d | %-16.16s | %8.2f | %5d | %04d-%02d-%02d | ", id[pos], name[pos], price[pos], qty[pos], expiry[pos] / 10000, expiry[pos] / 100 % 100, expiry[pos] % 100);
                    if (expiry[pos] < today)
                    {
                        printf("%-13s |\n", "EXPIRED");
                    }
                    else if (expiry[pos] <= soon_limit)
                    {
                        printf("%-13s |\n", "EXPIRING SOON");
                    }
                    else if (qty[pos] < LOW_STOCK)
                    {
                        printf("%-13s |\n", "LOW STOCK");
                    }
                    else
                    {
                        printf("%-13s |\n", "OK");
                    }
                }
                printf("+------+------------------+----------+-------+------------+---------------+\n");
                printf(" Total medicines : %d      (prices are in Rs.)\n", count);
            }
        }
        else if (choice == 5)
        {
            printf("+=========================================================================+\n");
            printf("|                             DELETE MEDICINE                             |\n");
            printf("+=========================================================================+\n");
            printf("\n");
            printf(" Medicine ID              : ");
            while ((r = scanf("%d", &new_id)) != 1)
            {
                if (r == EOF) return 0;
                while ((ch = getchar()) != '\n' && ch != EOF);
                printf(" Invalid input. Enter a number: ");
            }
            pos = -1;
            for (i = 0; i < count; i++)
            {
                if (id[i] == new_id)
                {
                    pos = i;
                }
            }
            if (pos == -1)
            {
                printf("\n Medicine not found.\n");
            }
            else
            {
                printf(" Medicine                 : %s\n", name[pos]);
                printf(" Delete this medicine? (y/n) : ");
                scanf(" %c", &sure);
                if (sure == 'y' || sure == 'Y')
                {
                    for (i = pos; i < count - 1; i++)
                    {
                        id[i] = id[i + 1];
                        price[i] = price[i + 1];
                        qty[i] = qty[i + 1];
                        expiry[i] = expiry[i + 1];
                        strcpy(name[i], name[i + 1]);
                    }
                    count--;
                    printf("\n Medicine deleted.\n");
                }
                else
                {
                    printf("\n Delete cancelled.\n");
                }
            }
        }
        else if (choice == 6)
        {
            printf("+=========================================================================+\n");
            printf("|                               CREATE BILL                               |\n");
            printf("+=========================================================================+\n");
            printf("\n");
            printf(" Customer name (one word) : ");
            scanf("%29s", customer);
            printf("\n");

            item_count = 0;
            subtotal = 0;

            do
            {
                printf(" Medicine ID (0 = finish) : ");
                while ((r = scanf("%d", &new_id)) != 1)
                {
                    if (r == EOF) return 0;
                    while ((ch = getchar()) != '\n' && ch != EOF);
                    printf(" Invalid input. Enter a number: ");
                }
                if (new_id != 0)
                {
                    pos = -1;
                    for (i = 0; i < count; i++)
                    {
                        if (id[i] == new_id)
                        {
                            pos = i;
                        }
                    }
                    if (pos == -1)
                    {
                        printf(" Medicine not found.\n");
                    }
                    else
                    {
                        if (expiry[pos] < today)
                        {
                            printf(" %s is EXPIRED. It cannot be sold.\n", name[pos]);
                        }
                        else if (qty[pos] == 0)
                        {
                            printf(" %s is out of stock.\n", name[pos]);
                        }
                        else if (item_count >= 20)
                        {
                            printf(" Bill is full (maximum 20 items).\n");
                        }
                        else
                        {
                            printf(" %s  |  Rs. %.2f  |  Stock: %d\n", name[pos], price[pos], qty[pos]);
                            printf(" Quantity                 : ");
                            while ((r = scanf("%d", &want_qty)) != 1)
                            {
                                if (r == EOF) return 0;
                                while ((ch = getchar()) != '\n' && ch != EOF);
                                printf(" Invalid input. Enter a number: ");
                            }
                            if (want_qty <= 0)
                            {
                                printf(" Invalid quantity.\n");
                            }
                            else if (want_qty > qty[pos])
                            {
                                printf(" Not enough stock. Only %d available.\n", qty[pos]);
                            }
                            else
                            {
                                bill_pos[item_count] = pos;
                                bill_qty[item_count] = want_qty;
                                bill_amount[item_count] = want_qty * price[pos];
                                subtotal = subtotal + bill_amount[item_count];
                                qty[pos] = qty[pos] - want_qty;
                                item_count++;
                                printf(" Added: %d x %s = Rs. %.2f\n", want_qty, name[pos], want_qty * price[pos]);
                                if (qty[pos] < LOW_STOCK)
                                {
                                    printf(" Warning: only %d of %s left in stock.\n", qty[pos], name[pos]);
                                }
                            }
                        }
                    }
                    printf("\n");
                }
            } while (new_id != 0);

            if (item_count == 0)
            {
                printf(" No items added. Bill cancelled.\n");
            }
            else
            {
                discount = 0;
                if (subtotal >= discount_limit)
                {
                    discount = subtotal * discount_rate / 100;
                }
                gst = (subtotal - discount) * gst_rate / 100;
                grand = subtotal - discount + gst;

                system("cls");
                printf("+===================================================+\n");
                printf("|                   PHARMACY BILL                   |\n");
                printf("+===================================================+\n");
                printf(" Date     : %04d-%02d-%02d\n", t_year, t_month, t_day);
                printf(" Customer : %s\n\n", customer);
                printf("+-----+----------------------+-------+--------------+\n");
                printf("| No. | Medicine             |  Qty  |    Amount    |\n");
                printf("+-----+----------------------+-------+--------------+\n");
                units = 0;
                for (i = 0; i < item_count; i++)
                {
                    printf("| %-3d | %-20.20s | %5d | %12.2f |\n", i + 1, name[bill_pos[i]], bill_qty[i], bill_amount[i]);
                    units = units + bill_qty[i];
                }
                printf("+-----+----------------------+-------+--------------+\n");
                printf("\n");
                printf(" Subtotal       : Rs. %10.2f\n", subtotal);
                printf(" Discount (%.0f%%)  : Rs. %10.2f\n", discount_rate, discount);
                printf(" GST (%.0f%%)       : Rs. %10.2f\n", gst_rate, gst);
                printf(" -------------------------------------\n");
                printf(" GRAND TOTAL    : Rs. %10.2f\n", grand);
                printf(" -------------------------------------\n");
                printf("        Thank you. Get well soon!\n");

                sales_bills++;
                sales_items = sales_items + units;
                sales_income = sales_income + grand;

                fp = fopen("bills.txt", "a");
                if (fp != NULL)
                {
                    fprintf(fp, "%04d-%02d-%02d | Customer: %s | Items: %d | Total: Rs. %.2f\n", t_year, t_month, t_day, customer, item_count, grand);
                    fclose(fp);
                }
                else
                {
                    printf("\n Warning: could not save bill to bills.txt\n");
                }
            }
        }
        else if (choice == 7)
        {
            printf("+=========================================================================+\n");
            printf("|                                  ALERTS                                 |\n");
            printf("+=========================================================================+\n");
            printf("\n");

            printf(" EXPIRED MEDICINES (blocked from sale)\n");
            found = 0;
            for (i = 0; i < count; i++)
            {
                if (expiry[i] < today)
                {
                    printf("   %-4d %-16.16s expired on %04d-%02d-%02d\n", id[i], name[i], expiry[i] / 10000, expiry[i] / 100 % 100, expiry[i] % 100);
                    found = 1;
                }
            }
            if (found == 0)
            {
                printf("   None\n");
            }

            printf("\n EXPIRING WITHIN %d DAYS\n", SOON_DAYS);
            found = 0;
            for (i = 0; i < count; i++)
            {
                if (expiry[i] >= today && expiry[i] <= soon_limit)
                {
                    printf("   %-4d %-16.16s expires on %04d-%02d-%02d\n", id[i], name[i], expiry[i] / 10000, expiry[i] / 100 % 100, expiry[i] % 100);
                    found = 1;
                }
            }
            if (found == 0)
            {
                printf("   None\n");
            }

            printf("\n LOW STOCK (less than %d units)\n", LOW_STOCK);
            found = 0;
            for (i = 0; i < count; i++)
            {
                if (qty[i] < LOW_STOCK)
                {
                    printf("   %-4d %-16.16s only %d left\n", id[i], name[i], qty[i]);
                    found = 1;
                }
            }
            if (found == 0)
            {
                printf("   None\n");
            }
        }
        else if (choice == 8)
        {
            printf("+=========================================================================+\n");
            printf("|                           TODAY'S SALES REPORT                          |\n");
            printf("+=========================================================================+\n");
            printf("\n");
            printf(" Date                     : %04d-%02d-%02d\n", t_year, t_month, t_day);
            printf(" Bills created            : %d\n", sales_bills);
            printf(" Medicines sold (units)   : %d\n", sales_items);
            printf(" Total income             : Rs. %.2f\n", sales_income);
        }
        else if (choice == 9)
        {
            printf("+=========================================================================+\n");
            printf("|                              EDIT MEDICINE                              |\n");
            printf("+=========================================================================+\n");
            printf("\n");
            printf(" Medicine ID              : ");
            while ((r = scanf("%d", &new_id)) != 1)
            {
                if (r == EOF) return 0;
                while ((ch = getchar()) != '\n' && ch != EOF);
                printf(" Invalid input. Enter a number: ");
            }
            pos = -1;
            for (i = 0; i < count; i++)
            {
                if (id[i] == new_id)
                {
                    pos = i;
                }
            }
            if (pos == -1)
            {
                printf("\n Medicine not found.\n");
            }
            else
            {
                printf(" Medicine                 : %s\n", name[pos]);
                printf(" Current price            : Rs. %.2f\n", price[pos]);
                printf(" Current expiry           : %04d-%02d-%02d\n", expiry[pos] / 10000, expiry[pos] / 100 % 100, expiry[pos] % 100);
                printf("\n 1. Change price\n");
                printf(" 2. Change expiry date\n");
                printf(" Your choice              : ");
                while ((r = scanf("%d", &sub)) != 1)
                {
                    if (r == EOF) return 0;
                    while ((ch = getchar()) != '\n' && ch != EOF);
                    printf(" Invalid input. Enter a number: ");
                }
                if (sub == 1)
                {
                    do
                    {
                        printf(" New price (Rs.)          : ");
                        while ((r = scanf("%f", &new_price)) != 1)
                        {
                            if (r == EOF) return 0;
                            while ((ch = getchar()) != '\n' && ch != EOF);
                            printf(" Invalid input. Enter a number: ");
                        }
                    } while (new_price <= 0);
                    price[pos] = new_price;
                    printf("\n Price updated.\n");
                }
                else if (sub == 2)
                {
                    do
                    {
                        printf(" New expiry (YYYYMMDD)    : ");
                        while ((r = scanf("%d", &new_expiry)) != 1)
                        {
                            if (r == EOF) return 0;
                            while ((ch = getchar()) != '\n' && ch != EOF);
                            printf(" Invalid input. Enter a number: ");
                        }
                        ey = new_expiry / 10000;
                        em = new_expiry / 100 % 100;
                        ed = new_expiry % 100;
                        found = 0;
                        if (ey < 2000 || ey > 2100 || em < 1 || em > 12 || ed < 1)
                        {
                            found = 1;
                        }
                        else
                        {
                            dim = 31;
                            if (em == 4 || em == 6 || em == 9 || em == 11)
                            {
                                dim = 30;
                            }
                            else if (em == 2)
                            {
                                dim = 28;
                                if ((ey % 4 == 0 && ey % 100 != 0) || ey % 400 == 0)
                                {
                                    dim = 29;
                                }
                            }
                            if (ed > dim)
                            {
                                found = 1;
                            }
                        }
                        if (found == 1)
                        {
                            printf(" Invalid date. Example: 20271231\n");
                        }
                    } while (found == 1);
                    expiry[pos] = new_expiry;
                    printf("\n Expiry date updated.\n");
                }
                else
                {
                    printf("\n Invalid choice. Nothing changed.\n");
                }
            }
        }
        else if (choice == 10)
        {
            printf("+=========================================================================+\n");
            printf("|                          SALES HISTORY (PAST DAYS)                      |\n");
            printf("+=========================================================================+\n");
            printf("\n");
            fp = fopen("sales_history.txt", "r");
            if (fp == NULL)
            {
                printf(" No history yet. A day is saved here when the date changes.\n");
            }
            else
            {
                while (fgets(line, sizeof(line), fp) != NULL)
                {
                    printf(" %s", line);
                }
                fclose(fp);
            }
        }
        else if (choice == 0)
        {
            printf("\n");
            printf("+=========================================================================+\n");
            printf("|                DATA SAVED. THANK YOU FOR USING THE SYSTEM               |\n");
            printf("+=========================================================================+\n");
        }
        else
        {
            printf("\n Invalid choice. Please enter a number from 0 to 10.\n");
        }

        /* ---------- Save everything ---------- */
        fp = fopen("medicines.txt", "w");
        if (fp != NULL)
        {
            for (i = 0; i < count; i++)
            {
                fprintf(fp, "%d %s %.2f %d %d\n", id[i], name[i], price[i], qty[i], expiry[i]);
            }
            fclose(fp);
        }
        else
        {
            printf("\n Warning: could not save medicines.txt\n");
        }

        fp = fopen("sales.txt", "w");
        if (fp != NULL)
        {
            fprintf(fp, "%d %d %d %.2f\n", sales_date, sales_bills, sales_items, sales_income);
            fclose(fp);
        }
        else
        {
            printf("\n Warning: could not save sales.txt\n");
        }

        if (choice != 0)
        {
            printf("\n");
            system("pause");
        }

    } while (choice != 0);

    return 0;
}