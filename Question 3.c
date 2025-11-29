#include <stdio.h>
#include <string.h>
#include <time.h>

#define MAX 100

struct Employee {
    int id;
    char name[50];
    char department[20];
    char designation[20];
    float salary;
    char joiningDate[15];
    char phone[20];
    char email[50];
    int yearsExperience;
};

struct Employee emp[MAX];
int count = 0;

int calculateExperience(char date[]) {
    int d, m, y;
    sscanf(date, "%d/%d/%d", &d, &m, &y);

    time_t t = time(NULL);
    struct tm *curr = localtime(&t);

    int currentYear = curr->tm_year + 1900;
    return currentYear - y;
}

void addEmployee() {
    printf("\nEnter ID: ");
    scanf("%d", &emp[count].id);

    printf("Enter Name: ");
    scanf(" %[^\n]", emp[count].name);

    printf("Enter Department (IT/HR/Finance/Marketing/Operations): ");
    scanf("%s", emp[count].department);

    printf("Enter Designation (Intern/Junior/Senior/Manager/Director): ");
    scanf("%s", emp[count].designation);

    printf("Enter Salary: ");
    scanf("%f", &emp[count].salary);

    printf("Enter Joining Date (DD/MM/YYYY): ");
    scanf("%s", emp[count].joiningDate);

    printf("Enter Phone: ");
    scanf("%s", emp[count].phone);

    printf("Enter Email: ");
    scanf("%s", emp[count].email);

    emp[count].yearsExperience = calculateExperience(emp[count].joiningDate);

    count++;
    printf("\nEmployee Added Successfully!\n");
}

void displayEmployees() {
    printf("\n--- ALL EMPLOYEE RECORDS ---\n");
    for (int i = 0; i < count; i++) {
        printf("\nID: %d\nName: %s\nDept: %s\nDesignation: %s\nSalary: %.2f\nJoined: %s\nPhone: %s\nEmail: %s\nExperience: %d years\n",
               emp[i].id, emp[i].name, emp[i].department, emp[i].designation,
               emp[i].salary, emp[i].joiningDate, emp[i].phone, emp[i].email,
               emp[i].yearsExperience);
    }
}

void searchByDepartment() {
    char dept[20];
    printf("\nEnter Department to Search: ");
    scanf("%s", dept);

    printf("\n--- EMPLOYEES IN %s DEPARTMENT ---\n", dept);

    for (int i = 0; i < count; i++) {
        if (strcmp(emp[i].department, dept) == 0) {
            printf("%s (%s)\n", emp[i].name, emp[i].designation);
        }
    }
}

void searchByDesignation() {
    char des[20];
    printf("\nEnter Designation to Search: ");
    scanf("%s", des);

    printf("\n--- EMPLOYEES WITH DESIGNATION: %s ---\n", des);

    for (int i = 0; i < count; i++) {
        if (strcmp(emp[i].designation, des) == 0) {
            printf("%s (%s)\n", emp[i].name, emp[i].department);
        }
    }
}

void searchByExperience() {
    int exp;
    printf("\nEnter Minimum Experience: ");
    scanf("%d", &exp);

    printf("\n--- EMPLOYEES WITH >= %d YEARS EXPERIENCE ---\n", exp);

    for (int i = 0; i < count; i++) {
        if (emp[i].yearsExperience >= exp) {
            printf("%s - %d years\n", emp[i].name, emp[i].yearsExperience);
        }
    }
}

void departmentSalaryStats() {
    char dept[20];
    printf("\nEnter Department: ");
    scanf("%s", dept);

    float total = 0;
    int c = 0;

    for (int i = 0; i < count; i++) {
        if (strcmp(emp[i].department, dept) == 0) {
            total += emp[i].salary;
            c++;
        }
    }

    if (c == 0) {
        printf("\nNo employees in this department.\n");
        return;
    }

    printf("\nTotal Salary in %s: %.2f\nAverage Salary: %.2f\n", dept, total, total / c);
}

void applyAppraisal() {
    int id;
    float percent;

    printf("\nEnter Employee ID for Appraisal: ");
    scanf("%d", &id);

    printf("Enter Increment Percentage (5–15): ");
    scanf("%f", &percent);

    for (int i = 0; i < count; i++) {
        if (emp[i].id == id) {
            emp[i].salary += emp[i].salary * (percent / 100);
            printf("\nUpdated Salary: %.2f\n", emp[i].salary);
            return;
        }
    }
    printf("\nEmployee not found.\n");
}

void promotionEligible() {
    printf("\n--- EMPLOYEES ELIGIBLE FOR PROMOTION ---\n");
    for (int i = 0; i < count; i++) {
        if (emp[i].yearsExperience > 3) {
            printf("%s (%s) - %d years\n", emp[i].name, emp[i].designation, emp[i].yearsExperience);
        }
    }
}

int main() {
    int choice;

    do {
        printf("\n===== EMPLOYEE RECORD SYSTEM =====\n");
        printf("1. Add Employee\n");
        printf("2. Display All Employees\n");
        printf("3. Search by Department\n");
        printf("4. Search by Designation\n");
        printf("5. Search by Experience\n");
        printf("6. Department-wise Salary Stats\n");
        printf("7. Annual Appraisal\n");
        printf("8. Promotion Eligibility\n");
        printf("9. Exit\n");
        printf("Enter Choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addEmployee(); break;
            case 2: displayEmployees(); break;
            case 3: searchByDepartment(); break;
            case 4: searchByDesignation(); break;
            case 5: searchByExperience(); break;
            case 6: departmentSalaryStats(); break;
            case 7: applyAppraisal(); break;
            case 8: promotionEligible(); break;
            case 9: return 0;
            default: printf("\nInvalid Choice!\n");
        }

    } while (choice != 9);

    return 0;
}