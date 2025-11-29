#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "user_auth.h"
#include "ride_management.h"
#include "booking.h"
#include "ride_matching.h"
#include "driver_view.h"
#include "rider_view.h"
#include "map.h"

// ANSI color codes
#define RESET "\x1b[0m"
#define CYAN "\x1b[36m"
#define GREEN "\x1b[32m"
#define RED "\x1b[31m"

int main() {
    loadLocations();
    loadRidesToList();

    int ch, loginStatus = 0;

    while (1) {
        system("cls"); // clear screen on Windows

        if (!loginStatus) {
            printf(CYAN "\n===== CoRide: Welcome =====\n" RESET);
            printf("1. Register\n2. Login\n3. Exit\n");
            printf("Enter choice: ");
            scanf("%d", &ch);

            if (ch == 1) {
                registerUser();
            } else if (ch == 2) {
                loginStatus = loginUser();
            } else if (ch == 3) {
                printf(GREEN "Goodbye!\n" RESET);
                break;
            } else {
                printf(RED "Invalid choice. Try again.\n" RESET);
                getchar(); // pause for input
            }
        } else {
            int role;
            printf(CYAN "\n===== CoRide: Select Role =====\n" RESET);
            printCityLayout(); // Show city map layout for user reference
            printf("1. Driver\n2. Rider\n3. Logout\n");
            printf("Enter choice: ");
            scanf("%d", &role);

            if (role == 1) {
                int driverChoice;
                system("cls");
                printf(CYAN "\n===== Driver Menu =====\n" RESET);
                printf("1. Add Ride\n2. View My Rides\n3. View Passengers\n4. Back\n");
                printf("Enter choice: ");
                scanf("%d", &driverChoice);

                switch(driverChoice) {
                    case 1: addRide(); break;
                    case 2: displayRides(); break;
                    case 3: viewPassengers(); break;
                    default: printf(RED "Invalid choice.\n" RESET);
                }
            } else if (role == 2) {
                int riderChoice;
                system("cls");
                printf(CYAN "\n===== Rider Menu =====\n" RESET);
                printf("1. Search & Book Ride\n2. View Available Rides\n3. View My Bookings\n4. Back\n");
                printf("Enter choice: ");
                scanf("%d", &riderChoice);

                switch(riderChoice) {
                    case 1: searchRides(); break;
                    case 2: displayRides(); break;
                    case 3: viewMyBookings(); break;
                    default: printf(RED "Invalid choice.\n" RESET);
                }
            } else if (role == 3) {
                loginStatus = 0;
                printf(GREEN "Logged out successfully.\n" RESET);
                getchar(); // pause
            } else {
                printf(RED "Invalid choice. Try again.\n" RESET);
            }
        }

        printf("\nPress Enter to continue...");
        getchar(); getchar(); // pause for user
    }

    return 0;
}
