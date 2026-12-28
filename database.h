#ifndef DATABASE_H
#define DATABASE_H

#include "student.h"

int connectDatabase(void);
void disconnectDatabase(void);

int insertStudentDB(const Student* student);
int loadStudentsDB(void);
int updateStudentDB(const Student* student);
int deleteStudentDB(const char* studentID);

#endif