#ifndef BOOKING_H
#define BOOKING_H

#define MAX_NAME_LEN 50

struct Booking {
    char passenger_name[MAX_NAME_LEN];
    int priority;
    int ride_id;
    struct Booking *next;
};

extern struct Booking *bookingHead;

void addBooking();
void addBookingForUser(int ride_id, char *username);
void displayBookings();

#endif
