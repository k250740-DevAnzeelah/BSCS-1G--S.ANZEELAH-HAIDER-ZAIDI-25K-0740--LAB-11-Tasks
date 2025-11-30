#include <stdio.h>
#include <string.h>

struct Student {
    char name[50], grade[3];
    int roll;
    float m[3], per;
} s[100];

int n;

char* getGrade(float p) {
    if (p >= 90) return "A+";
    else if (p >= 80) return "A";
    else if (p >= 70) return "B+";
    else if (p >= 60) return "B";
    else if (p >= 50) return "C";
    else return "F";
}

int main() {
    printf("How many students are there? ");
    scanf("%d", &n);

    for (int i = 0; i < n; i++) {

        printf("\nEnter Name: "); getchar();
        fgets(s[i].name, 50, stdin);
        s[i].name[strcspn(s[i].name, "\n")] = 0;

        printf("Enter Roll Number: ");
        scanf("%d", &s[i].roll);

        for (int j = 0; j < 3; j++) {
            do {
                printf("Enter Marks %d (0-100): ", j + 1);
                scanf("%f", &s[i].m[j]);
            } while (s[i].m[j] < 0 || s[i].m[j] > 100);
        }
        s[i].per = (s[i].m[0] + s[i].m[1] + s[i].m[2]) / 3;
        strcpy(s[i].grade, getGrade(s[i].per));
    }

    float avg = 0;
    for (int i = 0; i < n; i++) avg += s[i].per;
    avg /= n;

    printf("\nClass Average = %.2f\n", avg);

    printf("\nStudents ABOVE Average:\n");
    for (int i = 0; i < n; i++)
        if (s[i].per > avg)
            printf("%s (%.2f)\n", s[i].name, s[i].per);

    printf("\nStudents BELOW Average:\n");
    for (int i = 0; i < n; i++)
        if (s[i].per < avg)
            printf("%s (%.2f)\n", s[i].name, s[i].per);

    int r;
    printf("\nSearch by Roll Number: ");
    scanf("%d", &r);

    for (int i = 0; i < n; i++)
        if (s[i].roll == r)
            printf("\nFOUND: %s | %.2f%% | %s\n",
                   s[i].name, s[i].per, s[i].grade);

    char nm[50];
    getchar();
    printf("\nSearch by Name: ");
    fgets(nm, 50, stdin);
    nm[strcspn(nm, "\n")] = 0;

    for (int i = 0; i < n; i++)
        if (!strcasecmp(s[i].name, nm))
            printf("\nFOUND: %s | %.2f%% | %s\n",
                   s[i].name, s[i].per, s[i].grade);

    char g[3];
    printf("\nEnter grade to search: ");
    scanf("%s", g);

    printf("\nStudents with grade %s:\n", g);
    for (int i = 0; i < n; i++)
        if (!strcasecmp(s[i].grade, g))
            printf("%s | %.2f%%\n", s[i].name, s[i].per);

    for (int i = 0; i < n; i++)
        for (int j = i + 1; j < n; j++)
            if (s[j].per > s[i].per) {
                struct Student t = s[i];
                s[i] = s[j];
                s[j] = t;
            }

    printf("\n--- STUDENT RANKING ---\n");
    for (int i = 0; i < n; i++)
        printf("%d) %s | %.2f%% | %s\n",
               i + 1, s[i].name, s[i].per, s[i].grade);

    return 0;
}

