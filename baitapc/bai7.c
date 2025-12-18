#include <stdio.h>

#define MAX_STUDENTS 50

// Khai báo cấu trúc Student (giống các bài trước)
typedef struct {
    int id;
    char name[50];
    int age;
    float gpa;
} Student;

// Hàm in danh sách sinh viên dạng bảng
void printStudents(Student students[], int n) {
    printf("+----+----------------+-----+------+\n");
    printf("| ID | Name           |Age | GPA  |\n");
    printf("+----+----------------+-----+------+\n");

    for (int i = 0; i < n; i++) {
        printf("| %2d | %-14s | %3d | %4.2f |\n",
               students[i].id,
               students[i].name,
               students[i].age,
               students[i].gpa);
    }

    printf("+----+----------------+-----+------+\n");
}

// Hàm hoán đổi 2 sinh viên
void swapStudent(Student *a, Student *b) {
    Student tmp = *a;
    *a = *b;
    *b = tmp;
}

// Hàm sắp xếp sinh viên theo GPA giảm dần (bubble sort)
void sortByGpaDesc(Student students[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (students[j].gpa < students[j + 1].gpa) {
                swapStudent(&students[j], &students[j + 1]);
            }
        }
    }
}

int main() {
    // Danh sách sinh viên ví dụ (GPA ngẫu nhiên)
    Student students[] = {
        {1, "Nguyen Van A", 20, 2.5f},
        {2, "Tran Thi B",   19, 3.0f},
        {3, "Le Van C",     21, 3.2f},
        {4, "Pham Thi D",   20, 3.8f},
        {5, "Hoang Van E",  22, 1.9f},
        {6, "Do Thi F",     19, 2.7f}
    };

    int n = sizeof(students) / sizeof(students[0]);

    printf("Danh sach ban dau:\n");
    printStudents(students, n);

    sortByGpaDesc(students, n);

    printf("Danh sach sau khi sap xep theo GPA giam dan:\n");
    printStudents(students, n);

    return 0;
}

