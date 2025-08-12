#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to represent a student
struct Student {
    int id;
    char name[50];
    int age;
    char grade[10];
};

// Function prototypes
void addStudent();
void viewStudents();
void updateStudent();
void deleteStudent();
void searchStudent();
void listAllStudents();

// Global file pointer
FILE *file;

int main() {
    int choice;

    while (1) {
        printf("\n==== School Management System ====\n");
        printf("1. Add Student\n");
        printf("2. View All Students\n");
        printf("3. Update Student\n");
        printf("4. Delete Student\n");
        printf("5. Search Student\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addStudent();
                break;
            case 2:
                viewStudents();
                break;
            case 3:
                updateStudent();
                break;
            case 4:
                deleteStudent();
                break;
            case 5:
                searchStudent();
                break;
            case 6:
                printf("Exiting the system. Goodbye!\n");
                return 0;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }

    return 0;
}

// Function to add a new student to the file
void addStudent() {
    struct Student student;
    file = fopen("students.dat", "ab");  // Open file in append mode
    if (file == NULL) {
        printf("Error opening file!\n");
        return;
    }

    printf("\nEnter Student ID: ");
    scanf("%d", &student.id);
    getchar();  // Consume newline left by scanf
    printf("Enter Student Name: ");
    fgets(student.name, sizeof(student.name), stdin);
    student.name[strcspn(student.name, "\n")] = 0;  // Remove newline character from name
    printf("Enter Student Age: ");
    scanf("%d", &student.age);
    getchar();
    printf("Enter Student Grade: ");
    fgets(student.grade, sizeof(student.grade), stdin);
    student.grade[strcspn(student.grade, "\n")] = 0;  // Remove newline character from grade

    fwrite(&student, sizeof(struct Student), 1, file);  // Write the student data to the file
    fclose(file);

    printf("Student added successfully!\n");
}

// Function to view all students
void viewStudents() {
    struct Student student;
    file = fopen("students.dat", "rb");  // Open file in read mode
    if (file == NULL) {
        printf("No students found.\n");
        return;
    }

    printf("\n===== List of Students =====\n");
    while (fread(&student, sizeof(struct Student), 1, file)) {
        printf("\nStudent ID: %d\n", student.id);
        printf("Name: %s\n", student.name);
        printf("Age: %d\n", student.age);
        printf("Grade: %s\n", student.grade);
        printf("============================\n");
    }

    fclose(file);
}

// Function to update a student's information
void updateStudent() {
    int id;
    struct Student student;
    int found = 0;

    file = fopen("students.dat", "rb+");  // Open file in read-write mode
    if (file == NULL) {
        printf("Error opening file!\n");
        return;
    }

    printf("\nEnter Student ID to update: ");
    scanf("%d", &id);

    while (fread(&student, sizeof(struct Student), 1, file)) {
        if (student.id == id) {
            found = 1;

            // Move the file pointer back to the correct position to update the record
            fseek(file, -sizeof(struct Student), SEEK_CUR);

            printf("Enter new Name: ");
            getchar();  // To consume newline from previous input
            fgets(student.name, sizeof(student.name), stdin);
            student.name[strcspn(student.name, "\n")] = 0;

            printf("Enter new Age: ");
            scanf("%d", &student.age);
            getchar();

            printf("Enter new Grade: ");
            fgets(student.grade, sizeof(student.grade), stdin);
            student.grade[strcspn(student.grade, "\n")] = 0;

            fwrite(&student, sizeof(struct Student), 1, file);  // Update student record
            printf("Student updated successfully!\n");
            break;
        }
    }

    fclose(file);
    if (!found) {
        printf("Student ID not found.\n");
    }
}

// Function to delete a student's record
void deleteStudent() {
    int id;
    struct Student student;
    FILE *tempFile;
    int found = 0;

    file = fopen("students.dat", "rb");  // Open file in read mode
    if (file == NULL) {
        printf("Error opening file!\n");
        return;
    }

    tempFile = fopen("temp.dat", "wb");  // Temporary file to store remaining records
    if (tempFile == NULL) {
        printf("Error creating temporary file!\n");
        fclose(file);
        return;
    }

    printf("\nEnter Student ID to delete: ");
    scanf("%d", &id);

    while (fread(&student, sizeof(struct Student), 1, file)) {
        if (student.id != id) {
            fwrite(&student, sizeof(struct Student), 1, tempFile);  // Copy all records except the deleted one
        } else {
            found = 1;
        }
    }

    fclose(file);
    fclose(tempFile);

    if (found) {
        remove("students.dat");  // Remove the original file
        rename("temp.dat", "students.dat");  // Rename temporary file to original file name
        printf("Student record deleted successfully!\n");
    } else {
        printf("Student ID not found.\n");
    }
}

// Function to search for a student by ID
void searchStudent() {
    int id;
    struct Student student;
    int found = 0;

    file = fopen("students.dat", "rb");  // Open file in read mode
    if (file == NULL) {
        printf("No students found.\n");
        return;
    }

    printf("\nEnter Student ID to search: ");
    scanf("%d", &id);

    while (fread(&student, sizeof(struct Student), 1, file)) {
        if (student.id == id) {
            found = 1;
            printf("\nStudent ID: %d\n", student.id);
            printf("Name: %s\n", student.name);
            printf("Age: %d\n", student.age);
            printf("Grade: %s\n", student.grade);
            break;
        }
    }

    fclose(file);

    if (!found) {
        printf("Student ID not found.\n");
    }
}

