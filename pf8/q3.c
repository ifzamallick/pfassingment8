#include <stdio.h>
#include <ctype.h>

void printRoutes(void) {
    printf("=== BUS TICKET BOOKING ===\n");
    printf("1. Karachi to Hyderabad : Rs. 800\n");
    printf("2. Karachi to Sukkur    : Rs. 2200\n");
    printf("3. Karachi to Multan    : Rs. 3500\n");
}

int getRouteNumber(void) {
    int route;
    do {
        printf("Enter route number (1 to 3): ");
        if (scanf("%d", &route) != 1) {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) {}
            route = 0;
        }
        if (route < 1 || route > 3) {
            printf("Invalid route number. Please choose 1 to 3.\n");
        }
    } while (route < 1 || route > 3);
    return route;
}

int getSeats(void) {
    int seats;
    do {
        printf("Enter number of seats (1 to 6): ");
        if (scanf("%d", &seats) != 1) {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) {}
            seats = 0;
        }
        if (seats < 1 || seats > 6) {
            printf("Invalid number of seats. Please enter 1 to 6.\n");
        }
    } while (seats < 1 || seats > 6);
    return seats;
}

double getSeatFare(int route) {
    switch (route) {
        case 1:
            return 800.0;
        case 2:
            return 2200.0;
        case 3:
            return 3500.0;
        default:
            return 0.0;
    }
}

double calculateTotalFare(double seatFare, int seats) {
    return seatFare * seats;
}

double addSeatTypeCharge(double total, char seatType) {
    if (seatType == 'B') {
        return total + (total * 0.30);
    }
    return total;
}

void printTicket(const char *routeName, int seats, char seatType, double finalFare) {
    printf("\n--- BUS TICKET ---\n");
    printf("Route      : %s\n", routeName);
    printf("Seats      : %d\n", seats);
    printf("Seat Type  : %s\n", (seatType == 'B') ? "Business" : "Economy");
    printf("Final Fare : Rs. %.2f\n", finalFare);
    printf("------------------\n\n");
}

int main(void) {
    double totalEarnings = 0.0;

    for (int i = 1; i <= 2; i++) {
        printf("Passenger %d of 2:\n", i);
        printRoutes();

        int route = getRouteNumber();
        int seats = getSeats();

        char seatType;
        do {
            printf("Enter seat type ('E' for Economy, 'B' for Business): ");
            scanf(" %c", &seatType);
            seatType = (char)toupper((unsigned char)seatType);
            if (seatType != 'E' && seatType != 'B') {
                printf("Invalid seat type. Enter 'E' or 'B'.\n");
            }
        } while (seatType != 'E' && seatType != 'B');

        double seatFare = getSeatFare(route);
        double totalFare = calculateTotalFare(seatFare, seats);
        double finalFare = addSeatTypeCharge(totalFare, seatType);

        const char *routeName;
        if (route == 1) {
            routeName = "Karachi to Hyderabad";
        } else if (route == 2) {
            routeName = "Karachi to Sukkur";
        } else {
            routeName = "Karachi to Multan";
        }

        printTicket(routeName, seats, seatType, finalFare);

        totalEarnings += finalFare;
    }

    printf("Total earnings of the bus company: Rs. %.2f\n", totalEarnings);

    return 0;
}