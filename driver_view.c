#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ride_management.h"
#include "booking.h"
#include "driver_view.h"
#include "user_auth.h"

void viewPassengers() {
    int rideID;
    printf("Enter Ride ID to see passengers: ");
    scanf("%d", &rideID);

    if (!isRideOwnedBy(rideID, currentUser)) {
        printf("You do not own this ride.\n");
        return;
    }

    FILE *bookings = fopen("bookings.txt", "r");
    if (!bookings) {
        printf("No passengers booked yet.\n");
        return;
    }

    struct Booking b;
    int passengerFound = 0;
    printf("\nPassengers for this ride:\n---------------------------\n");
    while (fscanf(bookings, "%49s %d %d", b.passenger_name, &b.priority, &b.ride_id) != EOF) {
        if (b.ride_id == rideID) {
            printf("Passenger: %s | Priority: %d\n", b.passenger_name, b.priority);
            passengerFound = 1;
        }
    }

    if (!passengerFound) printf("No passengers have booked this ride yet.\n");
    printf("---------------------------\n");
    fclose(bookings);
}
