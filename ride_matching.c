#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "ride_management.h"
#include "booking.h"
#include "map.h"
#include "user_auth.h"

void searchRides()
{
    char src[20], dst[20];
    printf("Enter source (A-H): ");
    scanf("%s", src);
    printf("Enter destination (A-H): ");
    scanf("%s", dst);

    src[0] = toupper((unsigned char)src[0]);
    dst[0] = toupper((unsigned char)dst[0]);

    int userSrc = nodeId(src);
    int userDst = nodeId(dst);

    if (userSrc == -1 || userDst == -1) {
        printf("Invalid location. Use A-H only.");
        return;
    }

    struct Ride *temp = rideHead;
    struct Ride *best = NULL;
    int bestMetric = 99999; 

    printf("\nMatching rides for your segment:\n");
    temp = rideHead;
    int foundAny = 0;
    while (temp != NULL) {
        if (temp->seats <= 0) { temp = temp->next; continue; }
        int rideStart = nodeId(temp->source);
        int rideEnd = nodeId(temp->destination);
        if (rideStart == -1 || rideEnd == -1) { temp = temp->next; continue; }
        int path[32], pathLen = 0;
        int dist = shortestPath(rideStart, rideEnd, path, &pathLen);
        if (dist < 0 || pathLen <= 0) { temp = temp->next; continue; }
        int iSrc = -1, iDst = -1;
        for (int i = 0; i < pathLen; ++i) {
            if (path[i] == userSrc) iSrc = i;
            if (path[i] == userDst) iDst = i;
        }
        if (iSrc != -1 && iDst != -1 && iSrc < iDst) {
            foundAny = 1;
            printf("Ride ID: %d | Driver: %s | %s → %s | Seats: %d\n", temp->ride_id, temp->driver_name, temp->source, temp->destination, temp->seats);
            printf("Complete route: ");
            for (int i = 0; i < pathLen; ++i) {
                printf("%s%s", nodeName(path[i]), (i == pathLen-1) ? "" : " -> ");
            }
            printf("\n");
        }
        temp = temp->next;
    }
    if (!foundAny) {
        printf("No matching ride found for that segment.\n");
        return;
    }

    temp = rideHead;
    while (temp != NULL)
    {
        int rideStart = nodeId(temp->source);
        int rideEnd = nodeId(temp->destination);
        if (rideStart == -1 || rideEnd == -1) {
            temp = temp->next;
            continue;
        }

        int path[32], pathLen = 0;
        int dist = shortestPath(rideStart, rideEnd, path, &pathLen);
        if (dist < 0 || pathLen <= 0) { temp = temp->next; continue; }


        int iSrc = -1, iDst = -1;
        for (int i = 0; i < pathLen; ++i) {
            if (path[i] == userSrc) iSrc = i;
            if (path[i] == userDst) iDst = i;
        }

        if (iSrc != -1 && iDst != -1 && iSrc < iDst) {
            
            int metric = iSrc * 100 + (iDst - iSrc);
            if (metric < bestMetric) {
                bestMetric = metric;
                best = temp;
            }
        }

        temp = temp->next;
    }

    if (best == NULL)
    {
        printf("No matching ride found for that segment.\n");
        return;
    }

    int bestStart = nodeId(best->source);
    int bestEnd = nodeId(best->destination);
    int bestPath[32], bestLen = 0;
    shortestPath(bestStart, bestEnd, bestPath, &bestLen);

    printf("Best Ride Found:\n");
    printf("Ride ID: %d | Driver: %s | %s → %s | Seats: %d\n",
           best->ride_id, best->driver_name, best->source, best->destination, best->seats);
    printf("Complete route: ");
    for (int i = 0; i < bestLen; ++i) {
        printf("%s%s", nodeName(bestPath[i]), (i == bestLen-1) ? "" : " -> ");
    }
    printf("\n");

    int segStart = -1, segEnd = -1;
    for (int i = 0; i < bestLen; ++i) {
        if (bestPath[i] == userSrc) segStart = i;
        if (bestPath[i] == userDst) segEnd = i;
    }
    if (segStart != -1 && segEnd != -1 && segStart < segEnd) {
        printf("Matched segment on driver's route: ");
        for (int i = segStart; i <= segEnd; ++i) {
            printf("%s%s", nodeName(bestPath[i]), (i == segEnd) ? "" : " -> ");
        }
        printf("");
    }

    if (best->seats > 0)
    {
        printf("Book this ride? (1 = yes): ");
        int ch;
        scanf("%d", &ch);
        if (ch == 1)
        {
            addBookingForUser(best->ride_id, currentUser);
        }
    }
    else
    {
        printf("No seats available.");
    }
}
