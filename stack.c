
#include <stdio.h>
#include "stack.h"
#include "student.h"
#include "database.h"
#include "algorithms.h"
#include "history.h"

#define MAX_UNDO 1000

typedef struct
{
    ActionType action;
    Student student;

} UndoRecord;

static UndoRecord undoStack[MAX_UNDO];
static int top = -1;

void pushAction(ActionType action, Student student)
{
    int i;

    if (top >= MAX_UNDO - 1)
    {
        // Discard the oldest undo record.
        for (i = 0; i < MAX_UNDO - 1; i++)
        {
            undoStack[i] = undoStack[i + 1];
        }

        top--;
    }

    top++;

    undoStack[top].action = action;
    undoStack[top].student = student;
}

void undoLastOperation(void)
{
    UndoRecord record;
    int index;
    int i;

    printf("\n========== UNDO LAST OPERATION ==========\n");

    if (top == -1)
    {
        printf("No operations to undo.\n");
        return;
    }

    record = undoStack[top];

    switch (record.action)
    {
    case ACTION_ADD:

        index = binarySearch(record.student.studentID);

        if (index == -1)
        {
            printf("Student record not found.\n");
            return;
        }

        if (!deleteStudentDB(record.student.studentID))
        {
            printf("Unable to undo addition.\n");
            return;
        }

        for (i = index; i < studentCount - 1; i++)
        {
            students[i] = students[i + 1];
        }

        studentCount--;

        addHistory("UNDO ADD", record.student.studentID);

        printf("Student addition successfully undone.\n");

        break;

    case ACTION_UPDATE:

        index = binarySearch(record.student.studentID);

        if (index == -1)
        {
            printf("Student record not found.\n");
            return;
        }

        if (!updateStudentDB(&record.student))
        {
            printf("Unable to undo update.\n");
            return;
        }

        students[index] = record.student;

        addHistory("UNDO UPDATE", record.student.studentID);

        printf("Previous student information restored.\n");

        break;

    case ACTION_DELETE:

        if (studentCount >= MAX_STUDENTS)
        {
            printf("Student storage is full.\n");
            return;
        }

        if (binarySearch(record.student.studentID) != -1)
        {
            printf("Student ID already exists.\n");
            return;
        }

        if (!insertStudentDB(&record.student))
        {
            printf("Unable to restore deleted student.\n");
            return;
        }

        students[studentCount++] = record.student;

        addHistory("UNDO DELETE", record.student.studentID);

        printf("Deleted student successfully restored.\n");

        break;

    default:

        printf("Unknown operation.\n");
        return;
    }

    // Pop only after a successful undo.
    top--;

    printf("Changes saved to SQL Server.\n");
}
