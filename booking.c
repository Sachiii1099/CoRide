#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "booking.h"
#include "ride_management.h"

struct Booking *bookingHead = NULL;

void addBooking() {
    struct Booking *newBooking = (struct Booking *)malloc(sizeof(struct Booking));
    if (!newBooking) return;
    FILE *fp = fopen("bookings.txt", "a");
    if (!fp) return;
    printf("Enter Passenger Name: ");
    scanf("%49s", newBooking->passenger_name);
    int choice;
    printf("Select Priority:\n1. High\n2. Medium\n3. Low\nEnter choice: ");
    scanf("%d", &choice);
    if (choice == 1) newBooking->priority = 1;
    else if (choice == 2) newBooking->priority = 2;
    else newBooking->priority = 3;
    printf("Enter Ride ID you want to book: ");
    scanf("%d", &newBooking->ride_id);
    newBooking->next = NULL;
    if (!bookingHead || newBooking->priority < bookingHead->priority) {
        newBooking->next = bookingHead;
        bookingHead = newBooking;
    } else {
        struct Booking *temp = bookingHead;
        while (temp->next && temp->next->priority <= newBooking->priority)
            temp = temp->next;
        newBooking->next = temp->next;
        temp->next = newBooking;
    }
    fprintf(fp, "%s %d %d\n", newBooking->passenger_name, newBooking->priority, newBooking->ride_id);
    fclose(fp);
    reduceSeat(newBooking->ride_id);
    printf("Booking added successfully for %s (Priority %d)\n", newBooking->passenger_name, newBooking->priority);
}

void addBookingForUser(int ride_id, char *username) {
    struct Booking *newBooking = (struct Booking *)malloc(sizeof(struct Booking));
    if (!newBooking) return;
    strcpy(newBooking->passenger_name, username);
    newBooking->priority = 2;
    newBooking->ride_id = ride_id;
    newBooking->next = NULL;
    if (!bookingHead || newBooking->priority < bookingHead->priority) {
        newBooking->next = bookingHead;
        bookingHead = newBooking;
    } else {
        struct Booking *temp = bookingHead;
        while (temp->next && temp->next->priority <= newBooking->priority)
            temp = temp->next;
        newBooking->next = temp->next;
        temp->next = newBooking;
    }
    FILE *fp = fopen("bookings.txt", "a");
    if (fp) {
        fprintf(fp, "%s %d %d\n", newBooking->passenger_name, newBooking->priority, newBooking->ride_id);
        fclose(fp);
    }
    reduceSeat(ride_id);
    printf("Booking added for %s on ride %d\n", username, ride_id);
}

void displayBookings() {
    FILE *fp = fopen("bookings.txt", "r");
    if (!fp) {
        printf("No bookings yet.\n");
        return;
    }
    printf("\nCurrent Bookings (Priority Order):\n");
    printf("--------------------------------\n");
    struct Booking b;
    while (fscanf(fp, "%49s %d %d", b.passenger_name, &b.priority, &b.ride_id) != EOF) {
        printf("Passenger: %s | Priority: %d | Ride ID: %d\n", b.passenger_name, b.priority, b.ride_id);
    }
    printf("--------------------------------\n");
    fclose(fp);
}
