#ifndef STUDENT_H
#define STUDENT_H

#define FILE_NAME "students.dat"
#define ADMIN_PASS "admin123"

typedef struct {
    int roll;
    char name[50];
    float marks;
} Student;

void addStudent();
void displayStudents();
void searchStudent();
void updateStudent();
void deleteStudent();
void sortByMarks();
int checkDuplicate(int roll);
int login();

#endif
