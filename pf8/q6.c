#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int n;
    do {
        printf("Enter number of days of temperature to store (1 to 10): ");
        if (scanf("%d", &n) != 1) {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) {}
            n = 0;
        }
        if (n < 1 || n > 10) {
            printf("Invalid input. Enter a number between 1 and 10.\n");
        }
    } while (n < 1 || n > 10);

    double *temp = (double *)malloc((size_t)n * sizeof(double));
    if (temp == NULL) {
        fprintf(stderr, "Memory allocation failed.\n");
        return 1;
    }

    for (int i = 0; i < n; i++) {
        do {
            printf("Enter temperature for Day %d (-10 to 55): ", i + 1);
            if (scanf("%lf", temp + i) != 1) {
                int ch;
                while ((ch = getchar()) != '\n' && ch != EOF) {}
                *(temp + i) = -100.0;
            }
            if (*(temp + i) < -10.0 || *(temp + i) > 55.0) {
                printf("Invalid temperature. Enter a value between -10 and 55.\n");
            }
        } while (*(temp + i) < -10.0 || *(temp + i) > 55.0);
    }

    printf("\n--- RECORDED TEMPERATURES ---\n");
    for (int i = 0; i < n; i++) {
        printf("Day %d: %.1f at address %p\n", i + 1, *(temp + i), (void *)(temp + i));
    }

    double *ptr = temp;
    double hottest = *ptr;
    double coldest = *ptr;
    int hotDaysCount = 0;

    for (int i = 0; i < n; i++) {
        if (*ptr > hottest) {
            hottest = *ptr;
        }
        if (*ptr < coldest) {
            coldest = *ptr;
        }
        if (*ptr > 40.0) {
            hotDaysCount++;
        }
        ptr++;
    }

    printf("\nHottest temperature : %.1f\n", hottest);
    printf("Coldest temperature : %.1f\n", coldest);
    printf("Days hotter than 40 : %d\n", hotDaysCount);

    free(temp);
    temp = NULL;

    printf("Memory has been successfully released.\n");

    return 0;
}