#ifndef FUNCTIONS_H
#define FUNCTIONS_H

#define MAX_EQUIPMENT 100    /* max equipment types */
#define MAX_ITEMS 20         /* max different items in one booking */
#define MAX_BOOKINGS 500     /* max bookings stored */
#define MAX_RENTALS 2000     /* max rental items stored */

#define EQUIPMENT_FILE "equipment.csv"
#define BOOKING_FILE "bookings.csv"
#define RENTAL_FILE "rentals.csv"

#define LOGIN_USER "admin"   /* login username (You have to change it here) */
#define LOGIN_PASS "1234"    /* login password (You have to change it here) */

/* Structures */

/* One type of equipment */
typedef struct {
    int id;
    char name[50];
    float rate;             /* price per day */
    int quantity;           /* total units owned */
} Equipment;

/* One customer booking */
typedef struct {
    int bookingNo;
    char customerName[50];
    char phone[20];
    char startDate[20];
    int days;
    float rentalTotal;
    float deposit;          /* 20% of rentalTotal */
    float total;
} Booking;

/* One equipment item inside a booking (linked by bookingNo) */
typedef struct {
    int bookingNo;
    int equipmentId;
    int quantity;
    int returned;           /* 0 = still on rent, 1 = returned */
} RentalItem;

/* Global variables */

/* extern = these variables are created in functions.c and shared with other files */
extern Equipment equipment[MAX_EQUIPMENT];
extern Booking bookings[MAX_BOOKINGS];
extern RentalItem rentals[MAX_RENTALS];

extern int equipmentCount;
extern int bookingCount;
extern int rentalCount;
extern int nextBookingNo;

/* Function declarations */

void loadEquipment(void);
void loadbookings(void);
void saveRecords(void);
void displayEquipment(void);
void searchEquipment(void);
void createBooking(void);
void viewBookings(void);
void returnEquipment(void);
void generateReports(void);

/* getAvailable: total quantity minus items currently on rent; findEquipment: position in array, or -1 */
int getAvailable(int id);
int findEquipment(int id);

int login(void);

void clearInput(void);
void pauseScreen(void);

#endif
