
#ifndef STUDENT_H
#define STUDENT_H

#define MAX_STUDENTS 1000

typedef struct
{
    char studentID[26];
    char firstName[51];
    char middleName[51];
    char lastName[51];
    char suffix[11];
    char program[11];
    int yearLevel;
    char section[11];
    char webmail[151];
    char contactNumber[21];
    char academicYear[16];
    char semester[21];
    char enrollmentStatus[21];

} Student;

extern Student students[MAX_STUDENTS];
extern int studentCount;

void addStudent(void);
void searchStudent(void);
void updateStudent(void);
void deleteStudent(void);
void displayStudents(void);

#endif
