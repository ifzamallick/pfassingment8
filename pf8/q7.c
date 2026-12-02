#include <stdio.h>

int findMax(int *p, int n) {
    int max = *p;
    for (int i = 1; i < n; i++) {
        if (*(p + i) > max) {
            max = *(p + i);
        }
    }
    return max;
}

int findMin(int *p, int n) {
    int min = *p;
    for (int i = 1; i < n; i++) {
        if (*(p + i) < min) {
            min = *(p + i);
        }
    }
    return min;
}

double findAverage(int *p, int n) {
    int sum = 0;
    for (int i = 0; i < n; i++) {
        sum += *(p + i);
    }
    return (double)sum / n;
}

int countAbove(int *p, int n, double avg) {
    int count = 0;
    for (int i = 0; i < n; i++) {
        if (*(p + i) > avg) {
            count++;
        }
    }
    return count;
}

void reverseArray(int *p, int n) {
    int *start = p;
    int *end = p + (n - 1);
    while (start < end) {
        int temp = *start;
        *start = *end;
        *end = temp;
        start++;
        end--;
    }
}

int searchMark(int *p, int n, int key) {
    for (int i = 0; i < n; i++) {
        if (*(p + i) == key) {
            return i;
        }
    }
    return -1;
}

void printArray(int *p, int n) {
    for (int i = 0; i < n; i++) {
        printf("%d ", *(p + i));
    }
    printf("\n");
}

int main(void) {
    int marks[10];
    int n = 10;

    for (int i = 0; i < n; i++) {
        do {
            printf("Enter marks for student %d (0 to 100): ", i + 1);
            if (scanf("%d", &marks[i]) != 1) {
                int ch;
                while ((ch = getchar()) != '\n' && ch != EOF) {}
                marks[i] = -1;
            }
            if (marks[i] < 0 || marks[i] > 100) {
                printf("Invalid marks. Enter a value between 0 and 100.\n");
            }
        } while (marks[i] < 0 || marks[i] > 100);
    }

    int highest = findMax(marks, n);
    int lowest = findMin(marks, n);
    double avg = findAverage(marks, n);
    int aboveAvgCount = countAbove(marks, n, avg);

    int passCount = 0;
    for (int i = 0; i < n; i++) {
        if (*(marks + i) >= 40) {
            passCount++;
        }
    }

    printf("\n--- CLASS RESULT REPORT ---\n");
    printf("Highest Mark          : %d\n", highest);
    printf("Lowest Mark           : %d\n", lowest);
    printf("Class Average         : %.2f\n", avg);
    printf("Students Above Average: %d\n", aboveAvgCount);
    printf("Pass Count (>= 40)    : %d\n", passCount);

    int key;
    printf("\nEnter a mark to search: ");
    scanf("%d", &key);
    int pos = searchMark(marks, n, key);
    if (pos != -1) {
        printf("Mark %d found at index %d (Roll #%d).\n", key, pos, pos + 1);
    } else {
        printf("Mark %d not found in the class.\n", key);
    }

    printf("\nMarks before reversing: ");
    printArray(marks, n);

    reverseArray(marks, n);

    printf("Marks after reversing : ");
    printArray(marks, n);

    return 0;
}