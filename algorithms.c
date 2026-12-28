#include <stdio.h>
#include <string.h>
#include "algorithms.h"

static void swap(Student* a, Student* b)
{
    Student temp = *a;
    *a = *b;
    *b = temp;
}

static int compareStudents(
    const Student* a, const Student* b, int byName)
{
    if (byName)
    {
        int result = _stricmp(a->lastName, b->lastName);

        if (result != 0)
            return result;

        result = _stricmp(a->firstName, b->firstName);

        if (result != 0)
            return result;
    }

    return _stricmp(a->studentID, b->studentID);
}

static int partition(int low, int high, int byName)
{
    Student pivot = students[high];
    int i = low - 1;
    int j;

    for (j = low; j < high; j++)
    {
        if (compareStudents(
            &students[j], &pivot, byName) <= 0)
        {
            i++;
            swap(&students[i], &students[j]);
        }
    }

    swap(&students[i + 1], &students[high]);

    return i + 1;
}

void quickSort(int low, int high, int byName)
{
    if (low < high)
    {
        int p = partition(low, high, byName);

        quickSort(low, p - 1, byName);
        quickSort(p + 1, high, byName);
    }
}

int binarySearch(const char* studentID)
{
    int low = 0;
    int high = studentCount - 1;

    // Binary Search requires records sorted by ID.
    quickSort(0, studentCount - 1, 0);

    while (low <= high)
    {
        int mid = low + (high - low) / 2;

        int result = _stricmp(
            students[mid].studentID, studentID);

        if (result == 0)
            return mid;

        if (result < 0)
            low = mid + 1;
        else
            high = mid - 1;
    }

    return -1;
}

void sortStudents(void)
{
    char choice[20];

    printf("\n========== SORT STUDENTS ==========\n");
    printf("[1] Sort by Student ID\n");
    printf("[2] Sort by Name\n");
    printf("Enter your choice: ");

    if (fgets(choice, sizeof(choice), stdin) == NULL)
        return;

    choice[strcspn(choice, "\n")] = '\0';

    if (strcmp(choice, "1") == 0)
    {
        quickSort(0, studentCount - 1, 0);
        printf("\nStudents sorted by ID.\n");
    }
    else if (strcmp(choice, "2") == 0)
    {
        quickSort(0, studentCount - 1, 1);
        printf("\nStudents sorted by name.\n");
    }
    else
    {
        printf("\nInvalid choice.\n");
        return;
    }

    displayStudents();
}