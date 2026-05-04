05.04 10:48 AM
Student.c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FILE_NAME "students.dat"

struct Student {
    int roll;
    char name[50];
    float m1, m2, m3;
    float total;
};

// Calculate total marks
void calculateTotal(struct Student *s) {
    s->total = s->m1 + s->m2 + s->m3;
}

// Add student record
void addStudent() {
    FILE *fp = fopen(FILE_NAME, "ab");

    // FIX 2: Proper error handling
    if (fp == NULL) {
        printf("Error opening file! Check folder permissions or compiler settings.\n");
        return;
    }

    struct Student s;

    printf("Enter Roll Number: ");
    scanf("%d", &s.roll);

    printf("Enter Name: ");
    scanf(" %[^\n]", s.name);

    printf("Enter marks of 3 subjects: ");
    scanf("%f %f %f", &s.m1, &s.m2, &s.m3);

    calculateTotal(&s);

    fwrite(&s, sizeof(s), 1, fp);

    fclose(fp);

    printf("Student added successfully!\n");
}

// Display all students
void displayStudents() {
    FILE *fp = fopen(FILE_NAME, "rb");

    if (fp == NULL) {
        printf("No records found OR file cannot be opened!\n");
        return;
    }

    struct Student s;

    printf("\n--- Student Records ---\n");

    while (fread(&s, sizeof(s), 1, fp)) {
        printf("Roll: %d | Name: %s | Marks: %.2f %.2f %.2f | Total: %.2f\n",
               s.roll, s.name, s.m1, s.m2, s.m3, s.total);
    }

    fclose(fp);
}

// Rank list
void rankList() {
    FILE *fp = fopen(FILE_NAME, "rb");

    if (fp == NULL) {
        printf("No records found OR file cannot be opened!\n");
        return;
    }

    struct Student s[100], temp;
    int count = 0;

    while (fread(&s[count], sizeof(struct Student), 1, fp)) {
        count++;
    }

    fclose(fp);

    if (count == 0) {
        printf("No student data available!\n");
        return;
    }

    // Sorting (descending order of total marks)
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (s[j].total < s[j + 1].total) {
                temp = s[j];
                s[j] = s[j + 1];
                s[j + 1] = temp;
            }
        }
    }

    printf("\n--- Rank List ---\n");

    for (int i = 0; i < count; i++) {
        printf("Rank %d: %s (Roll: %d) Total: %.2f\n",
               i + 1, s[i].name, s[i].roll, s[i].total);
    }
}

// Main menu
int main() {
    int choice;

    while (1) {
        printf("\n===== Student Management System =====\n");
        printf("1. Add Student Record\n");
        printf("2. Display All Records\n");
        printf("3. Show Rank List\n");
        printf("4. Exit\n");

        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addStudent();
                break;

            case 2:
                displayStudents();
                break;

            case 3:
                rankList();
                break;

            case 4:
                printf("Exiting program...\n");
                exit(0);

            default:
                printf("Invalid choice!\n");
        }
    }

    return 0;
}
