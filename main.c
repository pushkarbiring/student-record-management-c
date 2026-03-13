/*
 * Project: Student Record Management System
 * Author: Pushkar Biring
 * Description: A console-based CRUD application using C file handling to manage student data.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the file name where records will be stored
#define FILE_NAME "student_database.dat"

// Structure to hold student data
struct Student {
    int roll_no;
    char name[50];
    char course[50];
    float marks;
};

// Function Prototypes
void addStudent();
void viewAllStudents();
void searchStudent();
void deleteStudent();
void clearBuffer();

int main() {
    int choice;

    while (1) {
        printf("\n=====================================\n");
        printf("  Student Record Management System\n");
        printf("=====================================\n");
        printf("1. Add a New Student\n");
        printf("2. View All Students\n");
        printf("3. Search for a Student\n");
        printf("4. Delete a Student Record\n");
        printf("5. Exit\n");
        printf("-------------------------------------\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        clearBuffer(); // Clean up newline character left by scanf

        switch (choice) {
            case 1:
                addStudent();
                break;
            case 2:
                viewAllStudents();
                break;
            case 3:
                searchStudent();
                break;
            case 4:
                deleteStudent();
                break;
            case 5:
                printf("Exiting program... Goodbye!\n");
                exit(0);
            default:
                printf("Invalid choice! Please enter a number between 1 and 5.\n");
        }
    }
    return 0;
}

// Helper function to clear input buffer
void clearBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) { }
}

void addStudent() {
    FILE *fp;
    struct Student stu;

    // Open file in append-binary mode
    fp = fopen(FILE_NAME, "ab");
    if (fp == NULL) {
        printf("Error opening file!\n");
        return;
    }

    printf("\n--- Add New Student ---\n");
    printf("Enter Roll Number: ");
    scanf("%d", &stu.roll_no);
    clearBuffer();

    printf("Enter Full Name: ");
    scanf("%[^\n]", stu.name); // Read string with spaces
    clearBuffer();

    printf("Enter Course (e.g., B.Tech CSE): ");
    scanf("%[^\n]", stu.course);
    clearBuffer();

    printf("Enter Total Marks: ");
    scanf("%f", &stu.marks);

    // Write the struct to the file
    fwrite(&stu, sizeof(struct Student), 1, fp);
    fclose(fp);

    printf("\n[Success] Student record added successfully!\n");
}

void viewAllStudents() {
    FILE *fp;
    struct Student stu;
    int count = 0;

    // Open file in read-binary mode
    fp = fopen(FILE_NAME, "rb");
    if (fp == NULL) {
        printf("\nNo records found! (File does not exist yet)\n");
        return;
    }

    printf("\n========================================================\n");
    printf("%-10s %-20s %-15s %-10s\n", "Roll No", "Name", "Course", "Marks");
    printf("========================================================\n");

    // Read until End of File
    while (fread(&stu, sizeof(struct Student), 1, fp)) {
        printf("%-10d %-20s %-15s %-10.2f\n", stu.roll_no, stu.name, stu.course, stu.marks);
        count++;
    }
    
    fclose(fp);

    if (count == 0) {
        printf("The database is completely empty.\n");
    } else {
        printf("--------------------------------------------------------\n");
        printf("Total Records: %d\n", count);
    }
}

void searchStudent() {
    FILE *fp;
    struct Student stu;
    int search_roll, found = 0;

    fp = fopen(FILE_NAME, "rb");
    if (fp == NULL) {
        printf("\nNo database found!\n");
        return;
    }

    printf("\nEnter Roll Number to search: ");
    scanf("%d", &search_roll);

    while (fread(&stu, sizeof(struct Student), 1, fp)) {
        if (stu.roll_no == search_roll) {
            printf("\n--- Student Found ---\n");
            printf("Roll No: %d\n", stu.roll_no);
            printf("Name:    %s\n", stu.name);
            printf("Course:  %s\n", stu.course);
            printf("Marks:   %.2f\n", stu.marks);
            found = 1;
            break; // Stop searching once found
        }
    }

    if (!found) {
        printf("\n[Error] Student with Roll Number %d not found.\n", search_roll);
    }

    fclose(fp);
}

void deleteStudent() {
    FILE *fp, *tempFp;
    struct Student stu;
    int delete_roll, found = 0;

    fp = fopen(FILE_NAME, "rb");
    if (fp == NULL) {
        printf("\nNo database found!\n");
        return;
    }

    // Create a temporary file to store all records EXCEPT the one to delete
    tempFp = fopen("temp.dat", "wb");
    if (tempFp == NULL) {
        printf("\nError creating temporary file!\n");
        fclose(fp);
        return;
    }

    printf("\nEnter Roll Number of the student to delete: ");
    scanf("%d", &delete_roll);

    while (fread(&stu, sizeof(struct Student), 1, fp)) {
        if (stu.roll_no == delete_roll) {
            found = 1;
        } else {
            // Write to temp file if it's NOT the record we want to delete
            fwrite(&stu, sizeof(struct Student), 1, tempFp);
        }
    }

    fclose(fp);
    fclose(tempFp);

    if (found) {
        remove(FILE_NAME);               // Delete original file
        rename("temp.dat", FILE_NAME);   // Rename temp file to original file name
        printf("\n[Success] Record deleted successfully!\n");
    } else {
        remove("temp.dat");              // Delete temp file since nothing changed
        printf("\n[Error] Student with Roll Number %d not found.\n", delete_roll);
    }
}