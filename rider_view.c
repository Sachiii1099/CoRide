#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "booking.h"
#include "ride_management.h"
#include "user_auth.h"


void viewMyBookings() {
    char passengerName[50];
    strcpy(passengerName, currentUser);   

    if (strlen(passengerName) == 0) {
        printf("You are not logged in.\n");
        return;
    }

    FILE *fp = fopen("bookings.txt", "r");
    if (!fp) {
        printf("No bookings yet.\n");
        return;
    }

    printf("\nYour Bookings for user: %s\n", passengerName);
    printf("--------------------------------------------\n");

    struct Booking b;
    int found = 0;

    while (fscanf(fp, "%49s %d %d", b.passenger_name, &b.priority, &b.ride_id) != EOF) {

        if (strcmp(b.passenger_name, passengerName) == 0) {
            found = 1;

            FILE *rides = fopen("rides.txt", "r");
            if (!rides) continue;

            struct Ride r;
            
            while (fscanf(rides, "%d %49s %49s %19s %19s %11s %11s %d",
                          &r.ride_id, r.driver_name, r.driver_username,
                          r.source, r.destination, r.date, r.time_range, &r.seats) == 8) {

                if (r.ride_id == b.ride_id) {
                    printf("Ride ID: %d\n", r.ride_id);
                    printf("Driver: %s (%s)\n", r.driver_name, r.driver_username);
                    printf("Route: %s -> %s\n", r.source, r.destination);
                    printf("Date: %s   Time: %s\n", r.date, r.time_range);
                    printf("Priority: %d\n", b.priority);
                    printf("--------------------------------------------\n");
                    break;
                }
            }

            fclose(rides);
        }
    }

    if (!found) {
        printf("You have no bookings yet.\n");
    }

    fclose(fp);
}
