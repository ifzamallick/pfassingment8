#include <stdio.h>
#include <string.h>

void readMarks(int *m1, int *m2, int *m3) {
    int *marks[3] = {m1, m2, m3};
    for (int i = 0; i < 3; i++) {
        do {
            printf("Enter marks for subject %d (0 to 100): ", i + 1);
            if (scanf("%d", marks[i]) != 1) {
                int ch;
                while ((ch = getchar()) != '\n' && ch != EOF) {}
                *(marks[i]) = -1;
            }
            if (*(marks[i]) < 0 || *(marks[i]) > 100) {
                printf("Invalid marks. Enter a value between 0 and 100.\n");
            }
        } while (*(marks[i]) < 0 || *(marks[i]) > 100);
    }
}

void calculateStats(int m1, int m2, int m3, int *total, double *average, int *highest, int *lowest) {
    *total = m1 + m2 + m3;
    *average = (double)(*total) / 3.0;

    *highest = m1;
    if (m2 > *highest) *highest = m2;
    if (m3 > *highest) *highest = m3;

    *lowest = m1;
    if (m2 < *lowest) *lowest = m2;
    if (m3 < *lowest) *lowest = m3;
}

void swapMarks(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

void sortMarksDescending(int *m1, int *m2, int *m3) {
    if (*m1 < *m2) swapMarks(m1, m2);
    if (*m1 < *m3) swapMarks(m1, m3);
    if (*m2 < *m3) swapMarks(m2, m3);
}

void addGraceMarks(int *mark, int grace) {
    if (*mark >= 35 && *mark <= 39) {
        if (grace < 0) grace = 0;
        if (grace > 5) grace = 5;
        *mark += grace;
        if (*mark > 40) {
            *mark = 40;
        }
    }
}

void findGrade(double avg, char *grade, char *remarks) {
    if (avg >= 80.0) {
        *grade = 'A';
        strcpy(remarks, "Excellent");
    } else if (avg >= 65.0) {
        *grade = 'B';
        strcpy(remarks, "Good");
    } else if (avg >= 50.0) {
        *grade = 'C';
        strcpy(remarks, "Good");
    } else if (avg >= 40.0) {
        *grade = 'D';
        strcpy(remarks, "Needs Improvement");
    } else {
        *grade = 'F';
        strcpy(remarks, "Needs Improvement");
    }
}

void incrementByValue(int x) {
    x += 10;
    printf("Inside incrementByValue     : x = %d\n", x);
}

void incrementByPointer(int *x) {
    *x += 10;
    printf("Inside incrementByPointer   : *x = %d\n", *x);
}

int main(void) {
    int totals[5];
    double averages[5];
    char grades[5];
    char remarks[5][30];

    for (int i = 0; i < 5; i++) {
        printf("\n=== Student %d ===\n", i + 1);
        int m1, m2, m3;
        readMarks(&m1, &m2, &m3);

        int grace;
        do {
            printf("Enter grace marks to apply if eligible (0 to 5): ");
            if (scanf("%d", &grace) != 1) {
                int ch;
                while ((ch = getchar()) != '\n' && ch != EOF) {}
                grace = -1;
            }
            if (grace < 0 || grace > 5) {
                printf("Invalid grace marks. Enter 0 to 5.\n");
            }
        } while (grace < 0 || grace > 5);

        addGraceMarks(&m1, grace);
        addGraceMarks(&m2, grace);
        addGraceMarks(&m3, grace);

        sortMarksDescending(&m1, &m2, &m3);

        int highest, lowest;
        calculateStats(m1, m2, m3, &totals[i], &averages[i], &highest, &lowest);
        findGrade(averages[i], &grades[i], remarks[i]);

        printf("Sorted Marks (High to Low): %d, %d, %d | Highest: %d | Lowest: %d\n",
               m1, m2, m3, highest, lowest);
    }

    printf("\n%-10s %-10s %-10s %-8s %-20s\n", "Student", "Total", "Average", "Grade", "Remarks");
    printf("--------------------------------------------------------------\n");
    for (int i = 0; i < 5; i++) {
        printf("%-10d %-10d %-10.2f %-8c %-20s\n",
               i + 1, totals[i], averages[i], grades[i], remarks[i]);
    }

    printf("\n--- COMPARISON DEMO ---\n");
    int num = 50;
    printf("Original value before calls : num = %d\n", num);

    incrementByValue(num);
    printf("After incrementByValue      : num = %d\n", num);

    incrementByPointer(&num);
    printf("After incrementByPointer    : num = %d\n", num);

    // Pass-by-value sends a copy of num, so modifying x inside incrementByValue leaves the original variable unchanged.
    // Pass-by-pointer passes the memory address of num, allowing incrementByPointer to modify the original variable directly.

    return 0;
}