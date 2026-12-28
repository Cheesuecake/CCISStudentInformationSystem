
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "student.h"
#include "database.h"
#include "algorithms.h"
#include "stack.h"
#include "history.h"

Student students[MAX_STUDENTS];
int studentCount = 0;

static void readInput(
    const char* label, char* value, int size)
{
    int ch;

    while (1)
    {
        printf("%s: ", label);

        if (fgets(value, size, stdin) == NULL)
            exit(EXIT_FAILURE);

        size_t length = strcspn(value, "\n");

        if (value[length] == '\n')
        {
            value[length] = '\0';
            return;
        }

        ch = getchar();

        if (ch == '\n' || ch == EOF)
            return;

        while ((ch = getchar()) != '\n' && ch != EOF);

        printf("Input is too long. Try again.\n");
    }
}

void addStudent(void)
{
    Student s = { 0 };
    char year[10];
    int i;

    printf("\n========== ADD STUDENT ==========\n\n");

    if (studentCount >= MAX_STUDENTS)
    {
        printf("Student storage is full.\n");
        return;
    }

    readInput("Student ID", s.studentID,
        sizeof(s.studentID));

    if (strlen(s.studentID) == 0)
    {
        printf("Student ID is required.\n");
        return;
    }

    for (i = 0; i < studentCount; i++)
    {
        if (strcmp(students[i].studentID,
            s.studentID) == 0)
        {
            printf("Student ID already exists.\n");
            return;
        }
    }

    readInput("First Name", s.firstName,
        sizeof(s.firstName));

    readInput("Middle Name", s.middleName,
        sizeof(s.middleName));

    readInput("Last Name", s.lastName,
        sizeof(s.lastName));

    readInput("Suffix (optional)", s.suffix,
        sizeof(s.suffix));

    readInput("Program (BSCS/BSIT)", s.program,
        sizeof(s.program));

    if (strcmp(s.program, "BSCS") != 0 &&
        strcmp(s.program, "BSIT") != 0)
    {
        printf("Invalid program.\n");
        return;
    }

    readInput("Year Level (1-4)", year,
        sizeof(year));

    if (strlen(year) != 1 ||
        year[0] < '1' || year[0] > '4')
    {
        printf("Invalid year level.\n");
        return;
    }

    s.yearLevel = year[0] - '0';

    readInput("Section", s.section,
        sizeof(s.section));

    readInput("PUP Webmail", s.webmail,
        sizeof(s.webmail));

    readInput("Contact Number", s.contactNumber,
        sizeof(s.contactNumber));

    readInput("Academic Year", s.academicYear,
        sizeof(s.academicYear));

    readInput("Semester", s.semester,
        sizeof(s.semester));

    readInput("Enrollment Status", s.enrollmentStatus,
        sizeof(s.enrollmentStatus));

    if (strlen(s.firstName) == 0 ||
        strlen(s.lastName) == 0 ||
        strlen(s.section) == 0 ||
        strlen(s.webmail) == 0)
    {
        printf("Required information is missing.\n");
        return;
    }

    for (i = 0; i < studentCount; i++)
    {
        if (_stricmp(students[i].webmail,
            s.webmail) == 0)
        {
            printf("Webmail already exists.\n");
            return;
        }
    }

    if (insertStudentDB(&s))
    {
        students[studentCount++] = s;

        pushAction(ACTION_ADD, s);
        addHistory("ADD", s.studentID);

        printf("\nStudent added successfully!\n");
        printf("Record saved to SQL Server.\n");
    }
    else
    {
        printf("\nFailed to add student.\n");
    }
}

void displayStudents(void)
{
    int i;

    printf("\n========== STUDENT RECORDS ==========\n");
    printf("Total Students: %d\n\n", studentCount);

    if (studentCount == 0)
    {
        printf("No student records found.\n");
        return;
    }

    for (i = 0; i < studentCount; i++)
    {
        Student s = students[i];

        printf("----------------------------------------\n");
        printf("Record No.       : %d\n", i + 1);
        printf("Student ID       : %s\n", s.studentID);
        printf("First Name       : %s\n", s.firstName);
        printf("Middle Name      : %s\n", s.middleName);
        printf("Last Name        : %s\n", s.lastName);
        printf("Suffix           : %s\n", s.suffix);
        printf("Program          : %s\n", s.program);
        printf("Year Level       : %d\n", s.yearLevel);
        printf("Section          : %s\n", s.section);
        printf("Webmail          : %s\n", s.webmail);
        printf("Contact Number   : %s\n", s.contactNumber);
        printf("Academic Year    : %s\n", s.academicYear);
        printf("Semester         : %s\n", s.semester);
        printf("Enrollment Status: %s\n", s.enrollmentStatus);
    }

    printf("----------------------------------------\n");
}


static void printStudent(const Student* s)
{
    printf("\n----------------------------------------\n");
    printf("Student ID       : %s\n", s->studentID);
    printf("First Name       : %s\n", s->firstName);
    printf("Middle Name      : %s\n", s->middleName);
    printf("Last Name        : %s\n", s->lastName);
    printf("Suffix           : %s\n", s->suffix);
    printf("Program          : %s\n", s->program);
    printf("Year Level       : %d\n", s->yearLevel);
    printf("Section          : %s\n", s->section);
    printf("Webmail          : %s\n", s->webmail);
    printf("Contact Number   : %s\n", s->contactNumber);
    printf("Academic Year    : %s\n", s->academicYear);
    printf("Semester         : %s\n", s->semester);
    printf("Enrollment Status: %s\n", s->enrollmentStatus);
    printf("----------------------------------------\n");
}

void searchStudent(void)
{
    char id[26];
    int index;

    printf("\n========== SEARCH STUDENT ==========\n");

    readInput("Enter Student ID", id, sizeof(id));

    index = binarySearch(id);

    if (index == -1)
    {
        printf("\nStudent not found.\n");
        return;
    }

    printf("\nStudent found!\n");
    printStudent(&students[index]);
}

static void editInput(
    const char* label, char* value, int size)
{
    char input[151];

    printf("Current %s: %s\n", label, value);

    readInput("New value (Enter to keep)",
        input, size);

    if (strlen(input) > 0)
        strcpy_s(value, size, input);
}

void updateStudent(void)
{
    char id[26];
    char year[10];
    int index;
    int i;
    Student updated;

    printf("\n========== UPDATE STUDENT ==========\n");

    readInput("Enter Student ID", id, sizeof(id));

    index = binarySearch(id);

    if (index == -1)
    {
        printf("\nStudent not found.\n");
        return;
    }

    updated = students[index];

    printStudent(&updated);

    printf("\nPress Enter to keep the current value.\n\n");

    editInput("First Name", updated.firstName,
        sizeof(updated.firstName));

    editInput("Middle Name", updated.middleName,
        sizeof(updated.middleName));

    editInput("Last Name", updated.lastName,
        sizeof(updated.lastName));

    editInput("Suffix", updated.suffix,
        sizeof(updated.suffix));

    editInput("Program", updated.program,
        sizeof(updated.program));

    if (strcmp(updated.program, "BSCS") != 0 &&
        strcmp(updated.program, "BSIT") != 0)
    {
        printf("Invalid program.\n");
        return;
    }

    printf("Current Year Level: %d\n",
        updated.yearLevel);

    readInput("New Year Level (1-4 or Enter)",
        year, sizeof(year));

    if (strlen(year) > 0)
    {
        if (strlen(year) != 1 ||
            year[0] < '1' || year[0] > '4')
        {
            printf("Invalid year level.\n");
            return;
        }

        updated.yearLevel = year[0] - '0';
    }

    editInput("Section", updated.section,
        sizeof(updated.section));

    editInput("Webmail", updated.webmail,
        sizeof(updated.webmail));

    editInput("Contact Number", updated.contactNumber,
        sizeof(updated.contactNumber));

    editInput("Academic Year", updated.academicYear,
        sizeof(updated.academicYear));

    editInput("Semester", updated.semester,
        sizeof(updated.semester));

    editInput("Enrollment Status",
        updated.enrollmentStatus,
        sizeof(updated.enrollmentStatus));

    for (i = 0; i < studentCount; i++)
    {
        if (i != index &&
            _stricmp(students[i].webmail,
                updated.webmail) == 0)
        {
            printf("Webmail already exists.\n");
            return;
        }
    }

    if (updateStudentDB(&updated))
    {
        pushAction(ACTION_UPDATE, students[index]);

        students[index] = updated;

        addHistory("UPDATE", updated.studentID);

        printf("\nStudent updated successfully!\n");
        printf("Changes saved to SQL Server.\n");
    }
    else
    {
        printf("\nFailed to update student.\n");
    }
}

void deleteStudent(void)
{
    char id[26];
    char confirmation[10];
    int index;
    int i;

    printf("\n========== DELETE STUDENT ==========\n");

    readInput("Enter Student ID", id, sizeof(id));

    index = binarySearch(id);

    if (index == -1)
    {
        printf("\nStudent not found.\n");
        return;
    }

    printStudent(&students[index]);

    readInput("Confirm deletion (Y/N)",
        confirmation, sizeof(confirmation));

    if (_stricmp(confirmation, "Y") != 0)
    {
        printf("\nDeletion cancelled.\n");
        return;
    }

    if (deleteStudentDB(students[index].studentID))
    {
        pushAction(ACTION_DELETE, students[index]);

        addHistory("DELETE", students[index].studentID);

        for (i = index; i < studentCount - 1; i++)
        {
            students[i] = students[i + 1];
        }

        studentCount--;

        printf("\nStudent deleted successfully!\n");
        printf("Record removed from SQL Server.\n");
    }
    else
    {
        printf("\nFailed to delete student.\n");
    }
}
