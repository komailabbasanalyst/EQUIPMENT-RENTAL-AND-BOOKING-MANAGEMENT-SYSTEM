#include "functions.h"
#include <stdio.h>
/* Main Function */

int main(void)
{
    int choice;

    /* Read saved data from the files into memory before the menu starts */
    loadEquipment();
    loadbookings();

    if (!login())          /* 3 wrong attempts = program closes */
    {
        printf("\nToo many failed attempts. Program closed.\n");
        return 0;
    }

    do
    {
        printf("\n\n");
        printf("============================================\n");
        printf("       EQUIPMENT RENTAL MANAGEMENT SYSTEM   \n");
        printf("============================================\n");

        printf("1. Display All Equipment\n");
        printf("2. Search Equipment\n");
        printf("3. Create New Booking\n");
        printf("4. View All Bookings\n");
        printf("5. Return Equipment\n");
        printf("6. Generate Rental Reports\n");
        printf("7. Exit\n");

        printf("============================================\n");
        printf("Enter Your Choice: ");

        if (scanf("%d", &choice) != 1)         /*It checks if user has input number between 1-7. != 1 means it's false, and if false (not 1-7) then print this*/
        {
            clearInput();                
            printf("Invalid input! Enter a number.\n");
            continue;
        }

        clearInput();

        /* Run the function that matches the chosen menu number */
        switch (choice)
        {
            case 1:
                displayEquipment();
                pauseScreen();
                break;

            case 2:
                searchEquipment();
                pauseScreen();
                break;

            case 3:
                createBooking();
                pauseScreen();
                break;

            case 4:
                viewBookings();
                pauseScreen();
                break;

            case 5:
                returnEquipment();
                pauseScreen();
                break;

            case 6:
                generateReports();
                pauseScreen();
                break;

            case 7:
                /* Save everything one last time before closing */
                saveRecords();
                printf("\nThank you for using our system!\n");
                printf("Program closed successfully.\n");
                break;

            default:
                printf("\nInvalid choice! Please select 1-7.\n");
        }

    } while (choice != 7); /* the program will run till the user selects option 7 to exit*/

    return 0;
}
