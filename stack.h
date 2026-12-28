#ifndef STACK_H
#define STACK_H

#include "student.h"

typedef enum
{
    ACTION_ADD,
    ACTION_UPDATE,
    ACTION_DELETE

} ActionType;

void pushAction(ActionType action, Student student);
void undoLastOperation(void);

#endif