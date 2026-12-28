
#include <stdio.h>
#include <stdlib.h>
#include <windows.h>

#include "database.h"
#include "student.h"
#include "algorithms.h"
#include "stack.h"
#include "history.h"

void displayMenu(void)
{
    printf("==================================================\n");
    printf("     POLYTECHNIC UNIVERSITY OF THE PHILIPPINES\n");
    printf("    COLLEGE OF COMPUTER AND INFORMATION SCIENCES\n");
    printf("\n");
    printf("          STUDENT INFORMATION SYSTEM\n");
    printf("==================================================\n");

    printf("\n[CONNECTED] CCISStudentDB\n");
    printf("Total Students: %d\n", studentCount);

    printf("\n------------------- MAIN MENU --------------------\n");

    printf("[1] Add Student\n");
    printf("[2] Search Student\n");
    printf("[3] Update Student\n");
    printf("[4] Delete Student\n");
    printf("[5] Display All Students\n");
    printf("[6] Sort Student Records\n");
    printf("[7] Undo Last Operation\n");
    printf("[8] View Activity History\n");
    printf("[0] Exit Program\n");

    printf("--------------------------------------------------\n");
    printf("Enter your choice: ");
}

int main(void)
{
    int choice;
    int ch;

    SetConsoleTitleA("PUP CCIS Student Information System");

    if (!connectDatabase())
    {
        printf("Unable to start the system.\n");
        return 1;
    }

    if (!loadStudentsDB())
    {
        printf("Unable to retrieve student records.\n");
        disconnectDatabase();
        return 1;
    }

    while (1)
    {
        system("cls");

        displayMenu();

        if (scanf_s("%d", &choice) != 1)
        {
            while ((ch = getchar()) != '\n' && ch != EOF);

            if (ch == EOF)
                break;

            printf("\nInvalid input. Please enter a number.\n");

            system("pause");
            continue;
        }

        while ((ch = getchar()) != '\n' && ch != EOF);

        switch (choice)
        {
        case 1:
            addStudent();
            break;

        case 2:
            searchStudent();
            break;

        case 3:
            updateStudent();
            break;

        case 4:
            deleteStudent();
            break;

        case 5:
            displayStudents();
            break;

        case 6:
            sortStudents();
            break;

        case 7:
            undoLastOperation();
            break;

        case 8:
            displayHistory();
            break;

        case 0:
            printf("\nThank you for using the system!\n");

            freeHistory();
            disconnectDatabase();

            return 0;

        default:
            printf("\nInvalid choice. Please try again.\n");
        }

        printf("\n");
        system("pause");
    }

    freeHistory();
    disconnectDatabase();

    return 0;
}
