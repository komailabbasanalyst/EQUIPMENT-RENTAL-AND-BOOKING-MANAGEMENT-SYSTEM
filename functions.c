#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "functions.h"

/* Global arrays: all data is kept in memory while the program runs */
Equipment equipment[MAX_EQUIPMENT];
Booking bookings[MAX_BOOKINGS];
RentalItem rentals[MAX_RENTALS];

/* Counters: how many records are stored in each array */
int equipmentCount = 0;
int bookingCount = 0;
int rentalCount = 0;
/* Next booking number to give (first booking is 1001) */
int nextBookingNo = 1001;

/* Clear input buffer */
void clearInput(void)
{   int ch = 0;      /* starting value must be given, otherwise loop may not run */
    while (ch != '\n' && ch != EOF)     
    {ch = getchar();}           
}                                
/* Pause screen */
void pauseScreen(void)
{   printf("\nPress Enter to continue...");
    getchar();                
}

/* Find equipment by ID */

int findEquipment(int id)
{
    for (int i = 0; i < equipmentCount; i++)
    { if (equipment[i].id == id)
            return i; }
     return -1;                
}

/* Calculate available equipment */

int getAvailable(int id)
{
    int index = findEquipment(id); 

    if (index == -1)
        return 0;

    int available = equipment[index].quantity;    
    for (int i = 0; i < rentalCount; i++)          
    {
        if (rentals[i].equipmentId == id &&         
            rentals[i].returned == 0)
        {
            available = available - rentals[i].quantity;
        }
    }

    return available;
}

/* Load equipment from CSV file */

void loadEquipment(void)
{
    FILE *fp = fopen(EQUIPMENT_FILE, "r"); 

    if (fp == NULL) 
    {
        printf("Equipment file not found!\n");
        printf("Creating a sample equipment file...\n");

        fp = fopen(EQUIPMENT_FILE, "w");  

        if (fp == NULL)
        {
            printf("Unable to create equipment file.\n");
            return;
        }
        /*jab khud se banne gi to ye ye input hoga */
        fprintf(fp, "101,Drill Machine,500,10\n");
        fprintf(fp, "102,Electric Generator,1500,5\n");
        fprintf(fp, "103,Air Compressor,1000,8\n");
        fprintf(fp, "104,Concrete Mixer,2000,4\n");
        fprintf(fp, "105,Water Pump,800,7\n");
        fprintf(fp, "106,Welding Machine,1200,6\n");

        fclose(fp); /* file is closed*/

        fp = fopen(EQUIPMENT_FILE, "r"); 
    }

    char line[200]; 

    while (fgets(line, sizeof(line), fp) != NULL &&
           equipmentCount < MAX_EQUIPMENT) 
    {
        Equipment e; 

        if (sscanf(line, "%d,%49[^,],%f,%d",          
                   &e.id, e.name, &e.rate, &e.quantity) == 4) /*sscanf() takes input from an existing string.sscanf(string, "format_specifier", &variables); , %49[^,] means to read 49 character till comma then exclude it.*/
        {                                                          
            equipment[equipmentCount++] = e;
        }
    }

    fclose(fp); /* file close*/
}

/* Load previous bookings and rental records */

void loadbookings(void)
{
    FILE *fp;
    char line[300];

    /* Part 1: read old bookings from bookings.csv */
    fp = fopen(BOOKING_FILE, "r");

    if (fp != NULL)
    {


        while (fgets(line, sizeof(line), fp) != NULL &&
               bookingCount < MAX_BOOKINGS)
        {
            if (sscanf(line, "%d,%49[^,],%19[^,],%19[^,],%d,%f,%f,%f",
                   &bookings[bookingCount].bookingNo,
                   bookings[bookingCount].customerName,
                   bookings[bookingCount].phone,
                   bookings[bookingCount].startDate,
                   &bookings[bookingCount].days,
                   &bookings[bookingCount].rentalTotal,
                   &bookings[bookingCount].deposit,
                   &bookings[bookingCount].total) == 8)   /* 8 values read = good line */
            {
                bookingCount++;
            }
        }

        fclose(fp);
    }

    /* Part 2: read old rental items from rentals.csv */
    fp = fopen(RENTAL_FILE, "r");

    if (fp != NULL)
    {
        rentalCount = 0;

        while (fgets(line, sizeof(line), fp) != NULL &&
               rentalCount < MAX_RENTALS)
        {
            if (sscanf(line, "%d,%d,%d,%d",
                   &rentals[rentalCount].bookingNo,
                   &rentals[rentalCount].equipmentId,
                   &rentals[rentalCount].quantity,
                   &rentals[rentalCount].returned) == 4)  /* 4 values read = good line */
            {
                rentalCount++;
            }
        }

        fclose(fp);
    }

    for (int i = 0; i < bookingCount; i++)
    {
        /* New booking numbers must continue after the highest old one */
        if (bookings[i].bookingNo >= nextBookingNo)
            nextBookingNo = bookings[i].bookingNo + 1;
    }
}


/* Write all bookings and rental items from memory back to the CSV files */
void saveRecords(void)
{
    FILE *fp;

    /* "w" replaces the whole file with the data currently in memory */
    fp = fopen(BOOKING_FILE, "w");

    if (fp != NULL)
    {
        for (int i = 0; i < bookingCount; i++)
        {
            fprintf(fp, "%d,%s,%s,%s,%d,%.2f,%.2f,%.2f\n",
                    bookings[i].bookingNo,
                    bookings[i].customerName,
                    bookings[i].phone,
                    bookings[i].startDate,
                    bookings[i].days,
                    bookings[i].rentalTotal,
                    bookings[i].deposit,
                    bookings[i].total);
        }

        fclose(fp);
    }
    else
    {
        printf("Error saving bookings!\n");
    }

    fp = fopen(RENTAL_FILE, "w");

    if (fp != NULL)
    {
        for (int i = 0; i < rentalCount; i++)
        {
            fprintf(fp, "%d,%d,%d,%d\n",
                    rentals[i].bookingNo,
                    rentals[i].equipmentId,
                    rentals[i].quantity,
                    rentals[i].returned);
        }

        fclose(fp);
    }
    else
    {
        printf("Error saving rental items!\n");
    }
}
/* Display equipment */

void displayEquipment(void)
{
    printf("\n============== EQUIPMENT LIST ==============\n");

    printf("%-8s %-25s %-12s %-12s %-12s\n",
           "ID", "Equipment", "Daily Rate",
           "Total Qty", "Available");

    for (int i = 0; i < equipmentCount; i++)
    {
        printf("%-8d %-25s Rs.%-9.2f %-12d %-12d\n",
               equipment[i].id,
               equipment[i].name,
               equipment[i].rate,
               equipment[i].quantity,
               getAvailable(equipment[i].id));
    }

    printf("============================================\n");
}

/* Search equipment */

void searchEquipment(void)
{
    int id;

    printf("\nEnter Equipment ID: ");
    if (scanf("%d", &id) != 1)
    {
        clearInput();
        printf("Invalid input!\n");
        return;
    }
    clearInput();

    int index = findEquipment(id);

    if (index == -1)
    {
        printf("Equipment not found!\n");
        return;
    }

    printf("\nEquipment Name: %s\n", equipment[index].name);
    printf("Daily Rental Rate: Rs. %.2f\n", equipment[index].rate);
    printf("Total Quantity: %d\n", equipment[index].quantity);
    printf("Available Quantity: %d\n", getAvailable(id));
}

/* Create new booking */

void createBooking(void)
{
    /* Stop if the arrays are full */
    if (bookingCount >= MAX_BOOKINGS ||
        rentalCount + MAX_ITEMS > MAX_RENTALS)
    {
        printf("\nStorage limit reached!\n");
        return;
    }

    /* b = the new booking, temp = items chosen for it (not saved until confirmed) */
    Booking b;
    RentalItem temp[MAX_ITEMS];

    int itemCount = 0;
    int id, qty;
    char choice;
    float subtotal = 0;

    printf("\n========== NEW RENTAL BOOKING ==========\n");

    printf("Enter Customer Name: ");
    if (fgets(b.customerName, sizeof(b.customerName), stdin) == NULL)
        return;
        
    /* fgets keeps the Enter (\n) at the end of the text, this removes it */
    b.customerName[strcspn(b.customerName, "\n")] = '\0';

    if (strlen(b.customerName) == 0)
    {
        printf("Customer name cannot be empty!\n");
        return;
    }

    printf("Enter Phone Number: ");
    if (fgets(b.phone, sizeof(b.phone), stdin) == NULL)
        return;
    b.phone[strcspn(b.phone, "\n")] = '\0';

    printf("Enter Rental Start Date (DD-MM-YYYY): ");
    if (fgets(b.startDate, sizeof(b.startDate), stdin) == NULL)
        return;
    b.startDate[strcspn(b.startDate, "\n")] = '\0';

    printf("Enter Number of Rental Days: ");

    if (scanf("%d", &b.days) != 1 || b.days <= 0)
    {
        clearInput();
        printf("Invalid rental duration!\n");
        return;
    }
    clearInput();

    if (equipmentCount == 0)
    {
        printf("No equipment available in the system!\n");
        return;
    }

    /* Select multiple equipment items */

    do
    {
        displayEquipment();

        printf("\nEnter Equipment ID (0 to finish): ");

        if (scanf("%d", &id) != 1)
        {
            clearInput();
            printf("Invalid ID!\n");
            return;
        }

        if (id == 0)
            break;

        int index = findEquipment(id);

        if (index == -1)
        {
            printf("Invalid Equipment ID!\n");
        }
        else if (itemCount >= MAX_ITEMS)
        {
            printf("Maximum items reached!\n");
            break;
        }
        else
        {
            /* Check that the same equipment is not added twice */
            int alreadySelected = 0;

            for (int i = 0; i < itemCount; i++)
            {
                if (temp[i].equipmentId == id)
                    alreadySelected = 1;
            }

            if (alreadySelected)
            {
                printf("This item is already selected!\n");
            }
            else
            {
                int available = getAvailable(id);   /* calculate once, use twice */

                printf("Available Quantity: %d\n", available);

                printf("Enter Required Quantity: ");

                if (scanf("%d", &qty) != 1)
                {
                    clearInput();
                    printf("Invalid quantity!\n");
                    return;
                }

                if (qty <= 0 || qty > available)
                {
                    printf("Insufficient quantity!\n");
                }
                else
                {
                    temp[itemCount].equipmentId = id;
                    temp[itemCount].quantity = qty;
                    temp[itemCount].returned = 0;

                    /* charge = daily rate x quantity x number of days */
                    float charge = equipment[index].rate *
                                   qty * b.days;

                    subtotal += charge;

                    itemCount++;

                    printf("Equipment added successfully!\n");
                }
            }
        }

        printf("\nAdd another equipment item? (Y/N): ");
        scanf(" %c", &choice);
        clearInput();

        if (choice == 'N' || choice == 'n')
            break;

    } while (1);

    if (itemCount == 0)
    {
        printf("\nNo equipment selected. Booking cancelled.\n");
        return;
    }

    /* Calculate final bill */

    b.bookingNo = nextBookingNo;
    b.rentalTotal = subtotal;
    /* Deposit is 20% of the rental charges, total = rent + deposit */
    b.deposit = subtotal * 0.20f;
    b.total = b.rentalTotal + b.deposit;

    printf("\n============== BOOKING BILL ==============\n");

    printf("Booking Number: %d\n", b.bookingNo);
    printf("Customer Name: %s\n", b.customerName);
    printf("Phone Number: %s\n", b.phone);
    printf("Start Date: %s\n", b.startDate);
    printf("Rental Days: %d\n", b.days);

    printf("\n%-25s %-8s %-12s %-12s\n",
           "Equipment", "Qty", "Daily Rate", "Total");

    for (int i = 0; i < itemCount; i++)
    {
        int index = findEquipment(temp[i].equipmentId);

        float charge = equipment[index].rate *
                       temp[i].quantity * b.days;

        printf("%-25s %-8d Rs.%-9.2f Rs.%-9.2f\n",
               equipment[index].name,
               temp[i].quantity,
               equipment[index].rate,
               charge);
    }

    printf("------------------------------------------\n");
    printf("Rental Charges: Rs. %.2f\n", b.rentalTotal);
    printf("Security Deposit (20%%): Rs. %.2f\n", b.deposit);
    printf("TOTAL PAYABLE: Rs. %.2f\n", b.total);

    printf("\nConfirm Booking? (Y/N): ");
    scanf(" %c", &choice);
    clearInput();

    if (choice == 'Y' || choice == 'y')
    {
        /* Confirmed: store booking and its items in the arrays, then save to files */
        bookings[bookingCount++] = b;

        for (int i = 0; i < itemCount; i++)
        {
            temp[i].bookingNo = b.bookingNo;
            rentals[rentalCount++] = temp[i];
        }

        nextBookingNo++;

        saveRecords();

        printf("\nBooking confirmed successfully!\n");
        printf("Your Booking Number is: %d\n", b.bookingNo);
    }
    else
    {
        printf("\nBooking cancelled.\n");
    }

    printf("==========================================\n");
}

/* View all bookings */

void viewBookings(void)
{
    printf("\n============== ALL BOOKINGS ==============\n");

    if (bookingCount == 0)
    {
        printf("No bookings found!\n");
        return;
    }

    for (int i = 0; i < bookingCount; i++)
    {
        printf("\nBooking Number: %d\n", bookings[i].bookingNo);
        printf("Customer: %s\n", bookings[i].customerName);
        printf("Phone: %s\n", bookings[i].phone);
        printf("Start Date: %s\n", bookings[i].startDate);
        printf("Rental Days: %d\n", bookings[i].days);
        printf("Rental Charges: Rs. %.2f\n", bookings[i].rentalTotal);
        printf("Security Deposit: Rs. %.2f\n", bookings[i].deposit);
        printf("Total: Rs. %.2f\n", bookings[i].total);

        printf("Equipment:\n");

        /* Show only the items that belong to this booking */
        for (int j = 0; j < rentalCount; j++)
        {
            if (rentals[j].bookingNo == bookings[i].bookingNo)
            {
                int index = findEquipment(rentals[j].equipmentId);

                if (index != -1)
                {
                    printf("  %s | Quantity: %d | %s\n",
                           equipment[index].name,
                           rentals[j].quantity,
                           rentals[j].returned ? "Returned" : "On Rent");
                }
            }
        }

        printf("------------------------------------------\n");
    }
}

/* Return equipment */

void returnEquipment(void)
{
    int bookingNo;
    int found = 0;

    printf("\n========== EQUIPMENT RETURN ==========\n");

    printf("Enter Booking Number: ");

    if (scanf("%d", &bookingNo) != 1)
    {
        clearInput();
        printf("Invalid booking number!\n");
        return;
    }
    clearInput();

    for (int i = 0; i < rentalCount; i++)
    {
        if (rentals[i].bookingNo == bookingNo &&
            rentals[i].returned == 0)
        {
            int index = findEquipment(rentals[i].equipmentId);

            if (index != -1)
            {
                printf("\nEquipment: %s\n", equipment[index].name);
                printf("Quantity: %d\n", rentals[i].quantity);

                /* returned = 1 means the item is back, so it becomes available again */
                rentals[i].returned = 1;
                found = 1;

                printf("Equipment returned successfully!\n");
            }
        }
    }

    if (found)
    {
        saveRecords();
        printf("\nAvailable equipment quantities updated.\n");
    }
    else
    {
        printf("\nNo active rental found for this booking.\n");
    }
}

/* Generate rental reports */

void generateReports(void)
{
    int active = 0;
    int returned = 0;
    float income = 0;

    printf("\n========== RENTAL REPORTS ==========\n");

    printf("Total Bookings: %d\n", bookingCount);

    for (int i = 0; i < bookingCount; i++)
    {
        /* Income = rental charges only (deposit is not counted) */
        income += bookings[i].rentalTotal;
    }

    for (int i = 0; i < rentalCount; i++)
    {
        if (rentals[i].returned == 0)
            active++;
        else
            returned++;
    }

    printf("Total Rental Income: Rs. %.2f\n", income);
    printf("Active Rental Items: %d\n", active);
    printf("Returned Rental Items: %d\n", returned);

    printf("\nEquipment Availability:\n");

    for (int i = 0; i < equipmentCount; i++)
    {
        printf("%-25s Available: %d\n",
               equipment[i].name,
               getAvailable(equipment[i].id));
    }

    printf("====================================\n");
}

/* Login: user gets 3 attempts. Returns 1 if correct, 0 if failed */

int login(void)
{
    char user[20], pass[20];

    /* User gets 3 attempts */
    for (int attempt = 1; attempt <= 3; attempt++)
    {
        printf("\n============== LOGIN ==============\n");

        printf("Username: ");
        /* %19s reads one word of max 19 characters (array size is 20) */
        scanf("%19s", user);

        printf("Password: ");
        scanf("%19s", pass);
        clearInput();

        /* strcmp gives 0 when both texts are equal */
        if (strcmp(user, LOGIN_USER) == 0 && strcmp(pass, LOGIN_PASS) == 0)
        {
            printf("\nLogin successful!\n");
            printf("\nWelcome %s!\n", LOGIN_USER);
            return 1;
        }

        printf("Wrong username or password! (%d attempt(s) left)\n", 3 - attempt);
    }

    return 0;
}
