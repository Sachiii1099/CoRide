#ifndef RIDE_MANAGEMENT_H
#define RIDE_MANAGEMENT_H

#define MAX_NAME_LEN 50

struct Ride {
    int ride_id;
    char driver_name[MAX_NAME_LEN];
    char driver_username[50];
    char source[20];
    char destination[20];
    char date[12];
    char time_range[12];
    int seats;
    struct Ride *next;
};

extern struct Ride *rideHead;

void addRide();
void displayRides();
void loadRidesToList();
int getNextRideID();
int reduceSeat(int ride_id);
int isRideOwnedBy(int ride_id, char *username);

#endif
