#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ride_management.h"
#include "user_auth.h"
#include "map.h"

struct Ride *rideHead = NULL;

int getNextRideID() {
    FILE *fp = fopen("rides.txt", "r");
    int lastID = 0;
    if (!fp) return 1;
    while (1) {
        struct Ride r;
        if (fscanf(fp, "%d %49s %49s %19s %19s %11s %11s %d",
                   &r.ride_id, r.driver_name, r.driver_username, r.source,
                   r.destination, r.date, r.time_range, &r.seats) != 8) break;
        if (r.ride_id > lastID) lastID = r.ride_id;
    }
    fclose(fp);
    return lastID + 1;
}

void loadRidesToList() {
    FILE *fp = fopen("rides.txt", "r");
    if (!fp) return;
    struct Ride temp;
    while (fscanf(fp, "%d %49s %49s %19s %19s %11s %11s %d",
                  &temp.ride_id, temp.driver_name, temp.driver_username, temp.source,
                  temp.destination, temp.date, temp.time_range, &temp.seats) == 8) {
        struct Ride *n = (struct Ride *)malloc(sizeof(struct Ride));
        *n = temp;
        n->next = NULL;
        if (!rideHead) rideHead = n;
        else {
            struct Ride *t = rideHead;
            while (t->next) t = t->next;
            t->next = n;
        }
    }
    fclose(fp);
}

void addRide() {
    struct Ride *newRide = (struct Ride *)malloc(sizeof(struct Ride));
    if (!newRide) return;
    FILE *fp = fopen("rides.txt", "a");
    if (!fp) {
        free(newRide);
        return;
    }
    newRide->ride_id = getNextRideID();
    printf("Enter Driver Name: ");
    scanf("%49s", newRide->driver_name);
    if (strlen(currentUser) > 0) strcpy(newRide->driver_username, currentUser);
    else strcpy(newRide->driver_username, newRide->driver_name);
    printf("Enter Source (A-H): ");
    scanf("%19s", newRide->source);
    printf("Enter Destination (A-H): ");
    scanf("%19s", newRide->destination);
    printf("Enter Date (YYYY-MM-DD): ");
    scanf("%11s", newRide->date);
    printf("Enter Time Range (HH:MM-HH:MM): ");
    scanf("%11s", newRide->time_range);
    printf("Enter Available Seats: ");
    scanf("%d", &newRide->seats);
    newRide->next = NULL;
    if (!rideHead) rideHead = newRide;
    else {
        struct Ride *t = rideHead;
        while (t->next) t = t->next;
        t->next = newRide;
    }
    fprintf(fp, "%d %s %s %s %s %s %s %d\n",
            newRide->ride_id, newRide->driver_name, newRide->driver_username,
            newRide->source, newRide->destination, newRide->date,
            newRide->time_range, newRide->seats);
    fclose(fp);
    printf("Ride added successfully. ID: %d\n", newRide->ride_id);
}

void displayRides() {
    FILE *fp = fopen("rides.txt", "r");
    if (!fp) {
        printf("No rides available.\n");
        return;
    }
    struct Ride r;
    printf("\nAvailable Rides:\n");
    printf("----------------------------------------------------------------------------------\n");
    printf("ID | Driver | DriverUser | From | To | Date | Time | Seats | Route\n");
    printf("----------------------------------------------------------------------------------\n");
    while (fscanf(fp, "%d %49s %49s %19s %19s %11s %11s %d",
                  &r.ride_id, r.driver_name, r.driver_username, r.source,
                  r.destination, r.date, r.time_range, &r.seats) == 8) {
        int start = nodeId(r.source);
        int end = nodeId(r.destination);
        int path[32], len = 0;
        shortestPath(start, end, path, &len);
        printf("%d | %s | %s | %s -> %s | %s | %s | %d | ",
               r.ride_id, r.driver_name, r.driver_username,
               r.source, r.destination, r.date, r.time_range, r.seats);
        for (int i = 0; i < len; ++i) {
            printf("%s%s", nodeName(path[i]), (i == len-1) ? "" : " -> ");
        }
        printf("\n");
    }
    printf("----------------------------------------------------------------------------------\n");
    fclose(fp);
}

void displayRidesWithRoutes() {
    FILE *fp = fopen("rides.txt", "r");
    if (!fp) {
        printf("No rides available.\n");
        return;
    }
    struct Ride r;
    printf("\nAvailable Rides with Complete Route:\n");
    printf("----------------------------------------------------------------------------------\n");
    printf("ID | Driver | From | To | Date | Time | Seats | Route\n");
    printf("----------------------------------------------------------------------------------\n");
    while (fscanf(fp, "%d %49s %49s %19s %19s %11s %11s %d",
                  &r.ride_id, r.driver_name, r.driver_username, r.source,
                  r.destination, r.date, r.time_range, &r.seats) == 8) {
        int start = nodeId(r.source);
        int end = nodeId(r.destination);
        int path[32], len = 0;
        shortestPath(start, end, path, &len);
        printf("%d | %s | %s -> %s | %s | %s | %d | ",
               r.ride_id, r.driver_name, r.source, r.destination, r.date, r.time_range, r.seats);
        for (int i = 0; i < len; ++i) {
            printf("%s%s", nodeName(path[i]), (i == len-1) ? "" : " -> ");
        }
        printf("\n");
    }
    printf("----------------------------------------------------------------------------------\n");
    fclose(fp);
}

int reduceSeat(int ride_id) {
    if (!rideHead) loadRidesToList();
    int found = 0;
    struct Ride *t = rideHead;
    while (t) {
        if (t->ride_id == ride_id) {
            if (t->seats > 0) {
                t->seats--;
                found = 1;
            } else return 0;
            break;
        }
        t = t->next;
    }
    if (!found) return 0;
    FILE *fp = fopen("rides.txt", "w");
    if (!fp) return 0;
    struct Ride *p = rideHead;
    while (p) {
        fprintf(fp, "%d %s %s %s %s %s %s %d\n",
                p->ride_id, p->driver_name, p->driver_username,
                p->source, p->destination, p->date, p->time_range, p->seats);
        p = p->next;
    }
    fclose(fp);
    return 1;
}

int isRideOwnedBy(int ride_id, char *username) {
    if (!rideHead) loadRidesToList();
    struct Ride *t = rideHead;
    while (t) {
        if (t->ride_id == ride_id) {
            if (strcmp(t->driver_username, username) == 0) return 1;
            else return 0;
        }
        t = t->next;
    }
    return 0;
}
