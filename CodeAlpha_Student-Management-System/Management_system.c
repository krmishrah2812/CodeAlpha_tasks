/*
 * ============================================================
 *  Project      : Student Management System
 *  Description  : A menu-driven C program to manage student
 *                 records using structures and file handling.
 *                 Supports Add, Delete, Update, Search, and
 *                 Display operations. Data is stored permanently
 *                 in a binary file "students.dat".
 *  Language     : C
 * ============================================================
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FILENAME "students.dat"
#define NAME_LEN 50
#define COURSE_LEN 30

/* ---------- Structure Definition ---------- */
typedef struct {
    int rollNo;
    char name[NAME_LEN];
    char course[COURSE_LEN];
    float marks;
} Student;

/* ---------- Function Prototypes ---------- */
void addStudent(void);
void deleteStudent(void);
void updateStudent(void);
void searchStudent(void);
void displayAllStudents(void);
int  getMenuChoice(void);
void clearInputBuffer(void);
int  studentExists(int rollNo);

int main(void) {
    int choice;

    do {
        printf("\n============ STUDENT MANAGEMENT SYSTEM ============\n");
        printf("1. Add Student Record\n");
        printf("2. Delete Student Record\n");
        printf("3. Update Student Record\n");
        printf("4. Search Student Record\n");
        printf("5. Display All Records\n");
        printf("6. Exit\n");
        printf("=====================================================\n");
        choice = getMenuChoice();

        switch (choice) {
            case 1: addStudent();         break;
            case 2: deleteStudent();      break;
            case 3: updateStudent();      break;
            case 4: searchStudent();      break;
            case 5: displayAllStudents(); break;
            case 6: printf("\nExiting program. Goodbye!\n"); break;
            default: printf("\nInvalid choice. Please select between 1-6.\n");
        }

    } while (choice != 6);

    return 0;
}

/* Clears leftover characters in the input buffer */
void clearInputBuffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

/* Gets and returns the user's menu choice */
int getMenuChoice(void) {
    int choice;
    printf("Enter your choice (1-6): ");
    if (scanf("%d", &choice) != 1) {
        clearInputBuffer();
        return -1;
    }
    clearInputBuffer();
    return choice;
}

/* Checks whether a roll number already exists in the file */
int studentExists(int rollNo) {
    FILE *fp = fopen(FILENAME, "rb");
    Student s;
    if (fp == NULL) return 0;

    while (fread(&s, sizeof(Student), 1, fp) == 1) {
        if (s.rollNo == rollNo) {
            fclose(fp);
            return 1;
        }
    }
    fclose(fp);
    return 0;
}

/* ---------- Add a new student record ---------- */
void addStudent(void) {
    Student s;
    FILE *fp = fopen(FILENAME, "ab");

    if (fp == NULL) {
        printf("\nError: Could not open file.\n");
        return;
    }

    printf("\n-- Add Student Record --\n");
    printf("Enter Roll No: ");
    scanf("%d", &s.rollNo);
    clearInputBuffer();

    if (studentExists(s.rollNo)) {
        printf("\nError: A student with Roll No %d already exists.\n", s.rollNo);
        fclose(fp);
        return;
    }

    printf("Enter Name: ");
    fgets(s.name, NAME_LEN, stdin);
    s.name[strcspn(s.name, "\n")] = '\0';

    printf("Enter Course: ");
    fgets(s.course, COURSE_LEN, stdin);
    s.course[strcspn(s.course, "\n")] = '\0';

    printf("Enter Marks: ");
    scanf("%f", &s.marks);
    clearInputBuffer();

    fwrite(&s, sizeof(Student), 1, fp);
    fclose(fp);

    printf("\nStudent record added successfully!\n");
}

/* ---------- Delete a student record by roll number ---------- */
void deleteStudent(void) {
    int rollNo, found = 0;
    Student s;

    FILE *fp = fopen(FILENAME, "rb");
    FILE *temp = fopen("temp.dat", "wb");

    if (fp == NULL || temp == NULL) {
        printf("\nError: No records found or could not open file.\n");
        if (fp) fclose(fp);
        if (temp) fclose(temp);
        return;
    }

    printf("\n-- Delete Student Record --\n");
    printf("Enter Roll No to delete: ");
    scanf("%d", &rollNo);
    clearInputBuffer();

    while (fread(&s, sizeof(Student), 1, fp) == 1) {
        if (s.rollNo == rollNo) {
            found = 1;
            continue;   /* Skip writing this record -> effectively deletes it */
        }
        fwrite(&s, sizeof(Student), 1, temp);
    }

    fclose(fp);
    fclose(temp);

    remove(FILENAME);
    rename("temp.dat", FILENAME);

    if (found)
        printf("\nStudent record deleted successfully!\n");
    else
        printf("\nNo student found with Roll No %d.\n", rollNo);
}

/* ---------- Update an existing student record ---------- */
void updateStudent(void) {
    int rollNo, found = 0;
    Student s;

    FILE *fp = fopen(FILENAME, "rb+");
    if (fp == NULL) {
        printf("\nError: No records found.\n");
        return;
    }

    printf("\n-- Update Student Record --\n");
    printf("Enter Roll No to update: ");
    scanf("%d", &rollNo);
    clearInputBuffer();

    while (fread(&s, sizeof(Student), 1, fp) == 1) {
        if (s.rollNo == rollNo) {
            found = 1;

            printf("Enter new Name: ");
            fgets(s.name, NAME_LEN, stdin);
            s.name[strcspn(s.name, "\n")] = '\0';

            printf("Enter new Course: ");
            fgets(s.course, COURSE_LEN, stdin);
            s.course[strcspn(s.course, "\n")] = '\0';

            printf("Enter new Marks: ");
            scanf("%f", &s.marks);
            clearInputBuffer();

            /* Move file pointer back to overwrite this record */
            fseek(fp, -(long)sizeof(Student), SEEK_CUR);
            fwrite(&s, sizeof(Student), 1, fp);

            printf("\nStudent record updated successfully!\n");
            break;
        }
    }

    fclose(fp);

    if (!found)
        printf("\nNo student found with Roll No %d.\n", rollNo);
}

/* ---------- Search for a student record by roll number ---------- */
void searchStudent(void) {
    int rollNo, found = 0;
    Student s;

    FILE *fp = fopen(FILENAME, "rb");
    if (fp == NULL) {
        printf("\nError: No records found.\n");
        return;
    }

    printf("\n-- Search Student Record --\n");
    printf("Enter Roll No to search: ");
    scanf("%d", &rollNo);
    clearInputBuffer();

    while (fread(&s, sizeof(Student), 1, fp) == 1) {
        if (s.rollNo == rollNo) {
            found = 1;
            printf("\n----------------------------------\n");
            printf("Roll No : %d\n", s.rollNo);
            printf("Name    : %s\n", s.name);
            printf("Course  : %s\n", s.course);
            printf("Marks   : %.2f\n", s.marks);
            printf("----------------------------------\n");
            break;
        }
    }

    fclose(fp);

    if (!found)
        printf("\nNo student found with Roll No %d.\n", rollNo);
}

/* ---------- Display all student records ---------- */
void displayAllStudents(void) {
    Student s;
    int count = 0;

    FILE *fp = fopen(FILENAME, "rb");
    if (fp == NULL) {
        printf("\nNo records found.\n");
        return;
    }

    printf("\n%-10s %-20s %-15s %-10s\n", "Roll No", "Name", "Course", "Marks");
    printf("--------------------------------------------------------\n");

    while (fread(&s, sizeof(Student), 1, fp) == 1) {
        printf("%-10d %-20s %-15s %-10.2f\n", s.rollNo, s.name, s.course, s.marks);
        count++;
    }

    fclose(fp);

    if (count == 0)
        printf("No records found.\n");
    else
        printf("--------------------------------------------------------\n");
}