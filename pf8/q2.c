#include <stdio.h>
#include <ctype.h>

void printHospitalHeader(void) {
    printf("CITY CARE HOSPITAL\n");
    printf("1. General Ward : Rs. 1500/day\n");
    printf("2. Semi-Private : Rs. 3500/day\n");
    printf("3. Private      : Rs. 6000/day\n");
}

int getRoomType(void) {
    int type;
    do {
        printf("Enter room type (1, 2 or 3): ");
        if (scanf("%d", &type) != 1) {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) {}
            type = 0;
        }
        if (type < 1 || type > 3) {
            printf("Invalid room type. Please choose 1, 2 or 3.\n");
        }
    } while (type < 1 || type > 3);
    return type;
}

int getDaysStayed(void) {
    int days;
    do {
        printf("Enter number of days stayed (1 to 30): ");
        if (scanf("%d", &days) != 1) {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) {}
            days = 0;
        }
        if (days < 1 || days > 30) {
            printf("Invalid number of days. Please enter 1 to 30.\n");
        }
    } while (days < 1 || days > 30);
    return days;
}

double calculateRoomCharges(int roomType, int days) {
    double rate = 0.0;
    switch (roomType) {
        case 1:
            rate = 1500.0;
            break;
        case 2:
            rate = 3500.0;
            break;
        case 3:
            rate = 6000.0;
            break;
        default:
            rate = 0.0;
            break;
    }
    return rate * days;
}

double calculateMedicineCharge(void) {
    double medicineBill;
    do {
        printf("Enter medicine bill: Rs. ");
        if (scanf("%lf", &medicineBill) != 1) {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) {}
            medicineBill = -1.0;
        }
        if (medicineBill < 0.0) {
            printf("Invalid medicine bill. Enter a non-negative amount.\n");
        }
    } while (medicineBill < 0.0);

    return medicineBill + (medicineBill * 0.05);
}

double applyStayDiscount(double total, int days) {
    if (days >= 7) {
        return total - (total * 0.08);
    }
    return total;
}

void printFinalBill(const char *roomName, int days, double roomCharges, double medicineCharges, double finalAmount) {
    printf("\n--- FINAL HOSPITAL BILL ---\n");
    printf("Room Type       : %s\n", roomName);
    printf("Days Stayed     : %d\n", days);
    printf("Room Charges    : Rs. %.2f\n", roomCharges);
    printf("Medicine Charges: Rs. %.2f\n", medicineCharges);
    printf("Final Amount    : Rs. %.2f\n", finalAmount);
    printf("---------------------------\n");
}

int main(void) {
    printHospitalHeader();

    int roomType = getRoomType();
    int days = getDaysStayed();

    double roomCharges = calculateRoomCharges(roomType, days);
    double medicineCharges = calculateMedicineCharge();

    double subTotal = roomCharges + medicineCharges;
    double finalAmount = applyStayDiscount(subTotal, days);

    char senior;
    do {
        printf("Is the patient a senior citizen? (y/n): ");
        scanf(" %c", &senior);
        senior = (char)tolower((unsigned char)senior);
        if (senior != 'y' && senior != 'n') {
            printf("Invalid choice. Enter 'y' or 'n'.\n");
        }
    } while (senior != 'y' && senior != 'n');

    if (senior == 'y') {
        finalAmount -= 1000.0;
        if (finalAmount < 0.0) {
            finalAmount = 0.0;
        }
    }

    const char *roomName;
    if (roomType == 1) {
        roomName = "General Ward";
    } else if (roomType == 2) {
        roomName = "Semi-Private";
    } else {
        roomName = "Private";
    }

    printFinalBill(roomName, days, roomCharges, medicineCharges, finalAmount);

    return 0;
}