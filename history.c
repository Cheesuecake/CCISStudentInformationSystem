
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "history.h"

typedef struct HistoryNode
{
    char action[30];
    char studentID[26];
    char timestamp[30];

    struct HistoryNode* next;

} HistoryNode;

static HistoryNode* head = NULL;
static HistoryNode* tail = NULL;

void addHistory(const char* action, const char* studentID)
{
    HistoryNode* newNode;
    time_t now;
    struct tm timeInfo;

    newNode = malloc(sizeof(HistoryNode));

    if (newNode == NULL)
    {
        printf("Unable to record activity history.\n");
        return;
    }

    strcpy_s(newNode->action,
        sizeof(newNode->action), action);

    strcpy_s(newNode->studentID,
        sizeof(newNode->studentID), studentID);

    now = time(NULL);
    localtime_s(&timeInfo, &now);

    strftime(newNode->timestamp,
        sizeof(newNode->timestamp),
        "%Y-%m-%d %H:%M:%S", &timeInfo);

    newNode->next = NULL;

    if (head == NULL)
    {
        head = newNode;
        tail = newNode;
    }
    else
    {
        tail->next = newNode;
        tail = newNode;
    }
}

void displayHistory(void)
{
    HistoryNode* current = head;
    int count = 1;

    printf("\n========== ACTIVITY HISTORY ==========\n");

    if (head == NULL)
    {
        printf("No activities recorded yet.\n");
        return;
    }

    while (current != NULL)
    {
        printf("\nActivity No. : %d\n", count++);
        printf("Action       : %s\n", current->action);
        printf("Student ID   : %s\n", current->studentID);
        printf("Date and Time: %s\n", current->timestamp);
        printf("--------------------------------------\n");

        current = current->next;
    }
}

void freeHistory(void)
{
    HistoryNode* current = head;

    while (current != NULL)
    {
        HistoryNode* temp = current;
        current = current->next;
        free(temp);
    }

    head = NULL;
    tail = NULL;
}
