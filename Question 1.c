#include <stdio.h>
#include <string.h>

#define MAX 100

struct Student {
    char name[50];
    int roll;
    float marks[3];
    float percentage;
    char grade[3];
};

void calculatePercentageAndGrade(struct Student *s) {
    float total = s->marks[0] + s->marks[1] + s->marks[2];
    s->percentage = total / 3;

    if (s->percentage >= 90) strcpy(s->grade, "A+");
    else if (s->percentage >= 80) strcpy(s->grade, "A");
    else if (s->percentage >= 70) strcpy(s->grade, "B+");
    else if (s->percentage >= 60) strcpy(s->grade, "B");
    else if (s->percentage >= 50) strcpy(s->grade, "C");
    else strcpy(s->grade, "F");
}

void inputStudent(struct Student *s) {
    printf("Enter name: ");
    scanf(" %[^\n]", s->name);

    printf("Enter roll number: ");
    scanf("%d", &s->roll);

    for (int i = 0; i < 3; i++) {
        do {
            printf("Enter marks for subject %d (0-100): ", i + 1);
            scanf("%f", &s->marks[i]);
            if (s->marks[i] < 0 || s->marks[i] > 100)
                printf("Invalid! Enter again.\n");
        } while (s->marks[i] < 0 || s->marks[i] > 100);
    }

    calculatePercentageAndGrade(s);
}

void displayStudent(struct Student s) {
    printf("\nName: %s\nRoll: %d\nPercentage: %.2f\nGrade: %s\n",
           s.name, s.roll, s.percentage, s.grade);
}

void findByGrade(struct Student list[], int n, char grade[]) {
    int found = 0;
    for (int i = 0; i < n; i++) {
        if (strcmp(list[i].grade, grade) == 0) {
            displayStudent(list[i]);
            found = 1;
        }
    }
    if (!found) printf("No students found with grade %s\n", grade);
}

void searchByRoll(struct Student list[], int n, int roll) {
    for (int i = 0; i < n; i++) {
        if (list[i].roll == roll) {
            displayStudent(list[i]);
            return;
        }
    }
    printf("Student not found!\n");
}

void searchByName(struct Student list[], int n, char name[]) {
    for (int i = 0; i < n; i++) {
        if (strcasecmp(list[i].name, name) == 0) {
            displayStudent(list[i]);
            return;
        }
    }
    printf("Student not found!\n");
}

float classAverage(struct Student list[], int n) {
    float total = 0;
    for (int i = 0; i < n; i++) total += list[i].percentage;
    return total / n;
}

void showAboveBelowAverage(struct Student list[], int n) {
    float avg = classAverage(list, n);
    printf("\nClass Average = %.2f\n", avg);

    printf("\n--- Students Above Average ---\n");
    for (int i = 0; i < n; i++)
        if (list[i].percentage > avg) displayStudent(list[i]);

    printf("\n--- Students Below Average ---\n");
    for (int i = 0; i < n; i++)
        if (list[i].percentage < avg) displayStudent(list[i]);
}

void sortByRank(struct Student list[], int n) {
    for (int i = 0; i < n - 1; i++)
        for (int j = i + 1; j < n; j++)
            if (list[j].percentage > list[i].percentage) {
                struct Student temp = list[i];
                list[i] = list[j];
                list[j] = temp;
            }

    printf("\n--- Student Ranking (Highest to Lowest) ---\n");
    for (int i = 0; i < n; i++) {
        printf("Rank %d:\n", i + 1);
        displayStudent(list[i]);
    }
}

int main() {
    struct Student list[MAX];
    int n, choice;

    printf("Enter number of students: ");
    scanf("%d", &n);

    for (int i = 0; i < n; i++) {
        printf("\n---- Enter Student %d ----\n", i + 1);
        inputStudent(&list[i]);
    }

    do {
        printf("\n===== MENU =====\n");
        printf("1. Display all students\n");
        printf("2. Find students by grade\n");
        printf("3. Search by roll number\n");
        printf("4. Search by name\n");
        printf("5. Show class average + above/below average\n");
        printf("6. Display ranking\n");
        printf("0. Exit\n");
        printf("Choose option: ");
        scanf("%d", &choice);

        if (choice == 1) {
            for (int i = 0; i < n; i++) displayStudent(list[i]);
        }
        else if (choice == 2) {
            char grade[3];
            printf("Enter grade to search: ");
            scanf("%s", grade);
            findByGrade(list, n, grade);
        }
        else if (choice == 3) {
            int roll;
            printf("Enter roll number: ");
            scanf("%d", &roll);
            searchByRoll(list, n, roll);
        }
        else if (choice == 4) {
            char name[50];
            printf("Enter name: ");
            scanf(" %[^\n]", name);
            searchByName(list, n, name);
        }
        else if (choice == 5) {
            showAboveBelowAverage(list, n);
        }
        else if (choice == 6) {
            sortByRank(list, n);
        }

    } while (choice != 0);

    return 0;
}
