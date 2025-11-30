#include <stdio.h>
#include <string.h>
#define MAX_EMP 200

struct Employee {
    int id;
    char name[50];
    char department[20];
    char designation[20];
    float salary;
    int joinDay, joinMonth, joinYear;
    char phone[20];
    char email[50];
};

struct Employee emp[MAX_EMP];
int empCount = 0;
int calculateExperience(int joinYear) {
    return 2025 - joinYear; 
}
void addEmployee() {
    struct Employee e;

    printf("\nEnter Employee ID: ");
    scanf("%d", &e.id);
    printf("Enter Name: ");
    getchar();
    fgets(e.name, 50, stdin);
    e.name[strcspn(e.name, "\n")] = 0;
    printf("\nSelect Department:\n1. IT\n2. HR\n3. Finance\n4. Marketing\n5. Operations\n");
    int d;
    scanf("%d", &d);
    switch(d) {
        case 1: strcpy(e.department, "IT"); break;
        case 2: strcpy(e.department, "HR"); break;
        case 3: strcpy(e.department, "Finance"); break;
        case 4: strcpy(e.department, "Marketing"); break;
        case 5: strcpy(e.department, "Operations"); break;
        default: strcpy(e.department, "Unknown");
    }
    printf("\nSelect Designation:\n1. Intern\n2. Junior\n3. Senior\n4. Manager\n5. Director\n");
    int des;
    scanf("%d", &des);
    switch(des) {
        case 1: strcpy(e.designation, "Intern"); break;
        case 2: strcpy(e.designation, "Junior"); break;
        case 3: strcpy(e.designation, "Senior"); break;
        case 4: strcpy(e.designation, "Manager"); break;
        case 5: strcpy(e.designation, "Director"); break;
        default: strcpy(e.designation, "Unknown");
    }

    printf("Enter Salary: ");
    scanf("%f", &e.salary);
    printf("Enter Joining Date (dd mm yyyy): ");
    scanf("%d %d %d", &e.joinDay, &e.joinMonth, &e.joinYear);
    printf("Enter Phone Number: ");
    scanf("%s", e.phone);
    printf("Enter Email: ");
    scanf("%s", e.email);
    emp[empCount++] = e;
    printf("\nEmployee Added Successfully!\n");
}
void showEmployee(struct Employee e) {
    printf("\n------------------------------------------------\n");
    printf("ID: %d\n", e.id);
    printf("Name: %s\n", e.name);
    printf("Department: %s\n", e.department);
    printf("Designation: %s\n", e.designation);
    printf("Salary: %.2f\n", e.salary);
    printf("Joining Date: %02d/%02d/%d\n", e.joinDay, e.joinMonth, e.joinYear);
    printf("Phone: %s\n", e.phone);
    printf("Email: %s\n", e.email);
    printf("Experience: %d years\n", calculateExperience(e.joinYear));
    printf("------------------------------------------------\n");
}
void searchByDepartment() {
    char dept[20];
    printf("\nEnter Department: ");
    scanf("%s", dept);
    for (int i = 0; i < empCount; i++) {
        if (strcmp(emp[i].department, dept) == 0) {
            showEmployee(emp[i]);
        }
    }
}
void searchByDesignation() {
    char des[20];
    printf("\nEnter Designation: ");
    scanf("%s", des);

    for (int i = 0; i < empCount; i++) {
        if (strcmp(emp[i].designation, des) == 0) {
            showEmployee(emp[i]);
        }
    }
}

void searchByExperience() {
    int exp;
    printf("\nEnter Minimum Experience: ");
    scanf("%d", &exp);

    for (int i = 0; i < empCount; i++) {
        if (calculateExperience(emp[i].joinYear) >= exp) {
            showEmployee(emp[i]);
        }
    }
}
void salaryStatistics() {
    char dept[20];
    printf("\nEnter Department: ");
    scanf("%s", dept);

    float total = 0;
    int count = 0;
    float max = -1, min = 999999;

    for (int i = 0; i < empCount; i++) {
        if (strcmp(emp[i].department, dept) == 0) {
            total += emp[i].salary;
            count++;

            if (emp[i].salary > max) max = emp[i].salary;
            if (emp[i].salary < min) min = emp[i].salary;
        }
    }

    if (count == 0) {
        printf("\nNo employees in this department.\n");
        return;
    }

    printf("\n----- Salary Statistics for %s Department -----\n", dept);
    printf("Total Salary: %.2f\n", total);
    printf("Average Salary: %.2f\n", total / count);
    printf("Highest Salary: %.2f\n", max);
    printf("Lowest Salary: %.2f\n", min);
}


void appraisal() {
    int id;
    printf("\nEnter Employee ID: ");
    scanf("%d", &id);

    for (int i = 0; i < empCount; i++) {
        if (emp[i].id == id) {

            int rating;
            printf("\nEnter Performance Rating (1-5): ");
            scanf("%d", &rating);

            float percent = 5 + (rating - 1) * 2.5;

            float inc = emp[i].salary * (percent / 100.0);
            emp[i].salary += inc;

            printf("\nSalary Increment Applied: %.2f%%\n", percent);
            printf("New Salary: %.2f\n", emp[i].salary);
            return;
        }
    }

    printf("\nEmployee Not Found!\n");
}

void promotionEligible() {
    printf("\n---- Employees Eligible for Promotion (>3 years) ----\n");

    for (int i = 0; i < empCount; i++) {
        int exp = calculateExperience(emp[i].joinYear);

        if (exp >= 3) {
            showEmployee(emp[i]);
        }
    }
}
int main() {
    int choice;

    while (1) {
        printf("\n============== EMPLOYEE RECORD SYSTEM ==============\n");
        printf("1. Add Employee\n");
        printf("2. Search by Department\n");
        printf("3. Search by Designation\n");
        printf("4. Search by Experience\n");
        printf("5. Salary Statistics (Department-wise)\n");
        printf("6. Annual Appraisal (Increment)\n");
        printf("7. Promotion Eligibility (>3 years)\n");
        printf("8. Exit\n");

        printf("\nEnter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addEmployee(); break;
            case 2: searchByDepartment(); break;
            case 3: searchByDesignation(); break;
            case 4: searchByExperience(); break;
            case 5: salaryStatistics(); break;
            case 6: appraisal(); break;
            case 7: promotionEligible(); break;
            case 8: return 0;
            default: printf("Invalid Choice!\n");
        }
    }

    return 0;
}

