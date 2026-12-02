#include <stdio.h>
#include <stdlib.h>

void displayStock(int *arr, int n) {
    if (n <= 0 || arr == NULL) {
        printf("Stock is currently empty.\n");
        return;
    }
    printf("Current Stock: ");
    for (int i = 0; i < n; i++) {
        printf("[%d]=%d ", i, *(arr + i));
    }
    printf("\n");
}

void printSummary(int *arr, int n) {
    if (n <= 0 || arr == NULL) {
        printf("Total stock: 0 | Lowest stock: N/A (empty)\n");
        return;
    }
    int total = 0;
    int lowest = *arr;
    int lowestPos = 0;

    for (int i = 0; i < n; i++) {
        total += *(arr + i);
        if (*(arr + i) < lowest) {
            lowest = *(arr + i);
            lowestPos = i;
        }
    }
    printf("Total stock: %d | Lowest stock: %d (at position %d)\n", total, lowest, lowestPos);
}

void sortStock(int *arr, int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (*(arr + j) > *(arr + j + 1)) {
                int temp = *(arr + j);
                *(arr + j) = *(arr + j + 1);
                *(arr + j + 1) = temp;
            }
        }
    }
}

int main(void) {
    int n;
    do {
        printf("Enter starting size n (3 to 8): ");
        if (scanf("%d", &n) != 1) {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) {}
            n = 0;
        }
        if (n < 3 || n > 8) {
            printf("Invalid size. Enter a value between 3 and 8.\n");
        }
    } while (n < 3 || n > 8);

    int *stock = (int *)malloc((size_t)n * sizeof(int));
    if (stock == NULL) {
        fprintf(stderr, "Memory allocation failed.\n");
        return 1;
    }

    for (int i = 0; i < n; i++) {
        do {
            printf("Enter stock for item %d: ", i);
            if (scanf("%d", stock + i) != 1) {
                int ch;
                while ((ch = getchar()) != '\n' && ch != EOF) {}
                *(stock + i) = -1;
            }
            if (*(stock + i) < 0) {
                printf("Invalid stock. Enter a non-negative number.\n");
            }
        } while (*(stock + i) < 0);
    }

    printSummary(stock, n);

    int choice;
    do {
        printf("\n=== GROCERY STOCK MENU ===\n");
        printf("1. Display stock\n");
        printf("2. Update stock of one item\n");
        printf("3. Insert a new item\n");
        printf("4. Delete an item\n");
        printf("5. Sort stock\n");
        printf("6. Exit\n");
        printf("Enter choice: ");

        if (scanf("%d", &choice) != 1) {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) {}
            choice = 0;
        }

        if (choice == 1) {
            displayStock(stock, n);
        } else if (choice == 2) {
            if (n <= 0) {
                printf("No items available to update.\n");
                continue;
            }
            int pos, newVal;
            printf("Enter position to update (0 to %d): ", n - 1);
            scanf("%d", &pos);
            if (pos < 0 || pos >= n) {
                printf("Invalid position.\n");
            } else {
                printf("Enter new stock value: ");
                scanf("%d", &newVal);
                if (newVal < 0) {
                    printf("Stock cannot be negative.\n");
                } else {
                    *(stock + pos) = newVal;
                    displayStock(stock, n);
                    printSummary(stock, n);
                }
            }
        } else if (choice == 3) {
            int pos, newVal;
            printf("Enter position to insert at (0 to %d): ", n);
            scanf("%d", &pos);
            if (pos < 0 || pos > n) {
                printf("Invalid position.\n");
            } else {
                printf("Enter new item stock value: ");
                scanf("%d", &newVal);
                if (newVal < 0) {
                    printf("Stock cannot be negative.\n");
                } else {
                    int *newArr = (int *)malloc((size_t)(n + 1) * sizeof(int));
                    if (newArr == NULL) {
                        fprintf(stderr, "Memory allocation failed.\n");
                        free(stock);
                        return 1;
                    }
                    for (int i = 0; i < pos; i++) {
                        *(newArr + i) = *(stock + i);
                    }
                    *(newArr + pos) = newVal;
                    for (int i = pos; i < n; i++) {
                        *(newArr + i + 1) = *(stock + i);
                    }
                    free(stock);
                    stock = newArr;
                    n++;
                    displayStock(stock, n);
                    printSummary(stock, n);
                }
            }
        } else if (choice == 4) {
            if (n <= 0) {
                printf("Stock is already empty.\n");
                continue;
            }
            int pos;
            printf("Enter position to delete (0 to %d): ", n - 1);
            scanf("%d", &pos);
            if (pos < 0 || pos >= n) {
                printf("Invalid position.\n");
            } else {
                int *newArr = NULL;
                if (n - 1 > 0) {
                    newArr = (int *)malloc((size_t)(n - 1) * sizeof(int));
                    if (newArr == NULL) {
                        fprintf(stderr, "Memory allocation failed.\n");
                        free(stock);
                        return 1;
                    }
                    for (int i = 0; i < pos; i++) {
                        *(newArr + i) = *(stock + i);
                    }
                    for (int i = pos + 1; i < n; i++) {
                        *(newArr + i - 1) = *(stock + i);
                    }
                }
                free(stock);
                stock = newArr;
                n--;
                displayStock(stock, n);
                printSummary(stock, n);
            }
        } else if (choice == 5) {
            if (n > 1) {
                sortStock(stock, n);
            }
            displayStock(stock, n);
            printSummary(stock, n);
        } else if (choice != 6) {
            printf("Invalid choice. Select 1 to 6.\n");
        }
    } while (choice != 6);

    free(stock);
    stock = NULL;

    return 0;
}