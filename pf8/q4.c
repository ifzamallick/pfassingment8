#include <stdio.h>

void printTaxiHeader(void) {
    printf("=== TAXI FARE CALCULATOR ===\n");
    printf("Base Fare       : Rs. 150\n");
    printf("First 10 km     : Rs. 60/km\n");
    printf("After 10 km     : Rs. 45/km\n");
    printf("Waiting Charge  : First 5 mins free, then Rs. 10/min\n");
    printf("Night Surcharge : +25%% (22:00 to 05:59)\n");
}

double getDistance(void) {
    double distance;
    do {
        printf("Enter distance in km (greater than 0, up to 200): ");
        if (scanf("%lf", &distance) != 1) {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) {}
            distance = 0.0;
        }
        if (distance <= 0.0 || distance > 200.0) {
            printf("Invalid distance. Enter a value between 0 (exclusive) and 200.\n");
        }
    } while (distance <= 0.0 || distance > 200.0);
    return distance;
}

int getWaitingTime(void) {
    int wait;
    do {
        printf("Enter waiting time in minutes (0 to 120): ");
        if (scanf("%d", &wait) != 1) {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) {}
            wait = -1;
        }
        if (wait < 0 || wait > 120) {
            printf("Invalid waiting time. Enter 0 to 120.\n");
        }
    } while (wait < 0 || wait > 120);
    return wait;
}

double calculateDistanceCharge(double distance) {
    double charge = 150.0;
    if (distance <= 10.0) {
        charge += distance * 60.0;
    } else {
        charge += (10.0 * 60.0) + ((distance - 10.0) * 45.0);
    }
    return charge;
}

double calculateWaitingCharge(int waitMinutes) {
    if (waitMinutes <= 5) {
        return 0.0;
    }
    return (waitMinutes - 5) * 10.0;
}

double addNightCharge(double fare, int hour) {
    if (hour >= 22 || hour < 6) {
        return fare + (fare * 0.25);
    }
    return fare;
}

void printReceipt(double distance, int waitMinutes, double finalFare) {
    printf("\n--- TRIP RECEIPT ---\n");
    printf("Distance     : %.2f km\n", distance);
    printf("Waiting Time : %d mins\n", waitMinutes);
    printf("Final Fare   : Rs. %.2f\n", finalFare);
    printf("--------------------\n\n");
}

int main(void) {
    double totalEarnings = 0.0;
    double highestFare = 0.0;

    for (int i = 1; i <= 3; i++) {
        printf("Trip %d of 3:\n", i);
        printTaxiHeader();

        double distance = getDistance();
        int waitMinutes = getWaitingTime();

        int hour;
        do {
            printf("Enter hour of the trip (0 to 23): ");
            if (scanf("%d", &hour) != 1) {
                int ch;
                while ((ch = getchar()) != '\n' && ch != EOF) {}
                hour = -1;
            }
            if (hour < 0 || hour > 23) {
                printf("Invalid hour. Enter 0 to 23.\n");
            }
        } while (hour < 0 || hour > 23);

        double distCharge = calculateDistanceCharge(distance);
        double waitCharge = calculateWaitingCharge(waitMinutes);
        double subTotal = distCharge + waitCharge;
        double finalFare = addNightCharge(subTotal, hour);

        printReceipt(distance, waitMinutes, finalFare);

        totalEarnings += finalFare;
        if (i == 1 || finalFare > highestFare) {
            highestFare = finalFare;
        }
    }

    printf("Total earnings of the day : Rs. %.2f\n", totalEarnings);
    printf("Highest fare of the day   : Rs. %.2f\n", highestFare);

    return 0;
}