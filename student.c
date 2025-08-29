#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include "student.h"

void addStudent() {
    int fd;
    Student s;

    printf("\nEnter Roll Number: ");
    scanf("%d", &s.roll);

    if (checkDuplicate(s.roll)) {
        printf("Roll number already exists!\n");
        return;
    }

    printf("Enter Name: ");
    getchar();
    fgets(s.name, sizeof(s.name), stdin);
    s.name[strcspn(s.name, "\n")] = 0;

    printf("Enter Marks: ");
    scanf("%f", &s.marks);

    fd = open(FILE_NAME, O_WRONLY | O_CREAT | O_APPEND, 0644);
    if (fd < 0) {
        perror("open");
        return;
    }

    if (write(fd, &s, sizeof(Student)) != sizeof(Student)) {
        perror("write");
    } else {
        printf("Student added successfully!\n");
    }

    close(fd);
}

void displayStudents() {
    int fd;
    Student s;

    fd = open(FILE_NAME, O_RDONLY);
    if (fd < 0) {
        printf("No records found!\n");
        return;
    }

    printf("\n%-10s %-30s %-10s\n", "Roll", "Name", "Marks");
    printf("------------------------------------------------------\n");

    while (read(fd, &s, sizeof(Student)) == sizeof(Student)) {
        printf("%-10d %-30s %-10.2f\n", s.roll, s.name, s.marks);
    }

    close(fd);
}

void searchStudent() {
    int fd;
    Student s;
    int roll, found = 0;
    char name[50];
    int ch;

    fd = open(FILE_NAME, O_RDONLY);
    if (fd < 0) {
        printf("No records found!\n");
        return;
    }

    printf("\nSearch by: 1. Roll Number  2. Name\nChoice: ");
    scanf("%d", &ch);

    if (ch == 1) {
        printf("Enter Roll Number: ");
        scanf("%d", &roll);

        while (read(fd, &s, sizeof(Student)) == sizeof(Student)) {
            if (s.roll == roll) {
                printf("\nRecord Found!\nRoll: %d\nName: %s\nMarks: %.2f\n",
                       s.roll, s.name, s.marks);
                found = 1;
                break;
            }
        }
    } else if (ch == 2) {
        printf("Enter Name: ");
        getchar();
        fgets(name, sizeof(name), stdin);
        name[strcspn(name, "\n")] = 0;

        while (read(fd, &s, sizeof(Student)) == sizeof(Student)) {
            if (strcasecmp(s.name, name) == 0) {
                printf("\nRecord Found!\nRoll: %d\nName: %s\nMarks: %.2f\n",
                       s.roll, s.name, s.marks);
                found = 1;
                break;
            }
        }
    }

    if (!found) printf("Record not found!\n");

    close(fd);
}

void updateStudent() {
    int fd;
    Student s;
    int roll, found = 0;

    fd = open(FILE_NAME, O_RDWR);
    if (fd < 0) {
        printf("No records found!\n");
        return;
    }

    printf("Enter Roll Number to Update: ");
    scanf("%d", &roll);

    while (read(fd, &s, sizeof(Student)) == sizeof(Student)) {
        if (s.roll == roll) {
            found = 1;

            printf("Enter New Name: ");
            getchar();
            fgets(s.name, sizeof(s.name), stdin);
            s.name[strcspn(s.name, "\n")] = 0;

            printf("Enter New Marks: ");
            scanf("%f", &s.marks);

            lseek(fd, -sizeof(Student), SEEK_CUR);
            write(fd, &s, sizeof(Student));

            printf("Record updated successfully!\n");
            break;
        }
    }

    if (!found) printf("Roll number not found!\n");

    close(fd);
}

void deleteStudent() {
    int fd, tempfd;
    Student s;
    int roll, found = 0;

    fd = open(FILE_NAME, O_RDONLY);
    if (fd < 0) {
        printf("No records found!\n");
        return;
    }

    tempfd = open("temp.dat", O_WRONLY | O_CREAT | O_TRUNC, 0644);

    printf("Enter Roll Number to Delete: ");
    scanf("%d", &roll);

    while (read(fd, &s, sizeof(Student)) == sizeof(Student)) {
        if (s.roll == roll) {
            found = 1;
            continue;
        }
        write(tempfd, &s, sizeof(Student));
    }

    close(fd);
    close(tempfd);

    remove(FILE_NAME);
    rename("temp.dat", FILE_NAME);

    if (found) printf("Record deleted successfully!\n");
    else printf("Roll number not found!\n");
}

void sortByMarks() {
    int fd;
    Student s[100];
    int n = 0, i, j;

    fd = open(FILE_NAME, O_RDONLY);
    if (fd < 0) {
        printf("No records found!\n");
        return;
    }

    while (read(fd, &s[n], sizeof(Student)) == sizeof(Student)) n++;
    close(fd);

    for (i = 0; i < n - 1; i++) {
        for (j = i + 1; j < n; j++) {
            if (s[i].marks < s[j].marks) {
                Student temp = s[i];
                s[i] = s[j];
                s[j] = temp;
            }
        }
    }

    printf("\nSorted by Marks (High to Low):\n");
    printf("%-10s %-30s %-10s\n", "Roll", "Name", "Marks");
    printf("------------------------------------------------------\n");
    for (i = 0; i < n; i++) {
        printf("%-10d %-30s %-10.2f\n", s[i].roll, s[i].name, s[i].marks);
    }
}

int checkDuplicate(int roll) {
    int fd;
    Student s;

    fd = open(FILE_NAME, O_RDONLY);
    if (fd < 0) return 0;

    while (read(fd, &s, sizeof(Student)) == sizeof(Student)) {
        if (s.roll == roll) {
            close(fd);
            return 1;
        }
    }
    close(fd);
    return 0;
}

int login() {
    char pass[20];
    printf("Enter Admin Password: ");
    scanf("%s", pass);
    return strcmp(pass, ADMIN_PASS) == 0;
}
