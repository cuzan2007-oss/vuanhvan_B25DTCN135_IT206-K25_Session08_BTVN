#include <stdio.h>

// Khai báo cấu trúc Student
typedef struct {
    int id;
    char name[50];
    int age;
    float gpa;
} Student;

int main() {
    // Khởi tạo sẵn 3 sinh viên mẫu
    Student students[3] = {
        {1, "Nguyen Van A", 20, 3.5},
        {2, "Tran Thi B",   19, 3.8},
        {3, "Le Van C",     21, 2.9}
    };

    int n = 3;

    // In tiêu đề bảng
    printf("+----+----------------+-----+------+\n");
    printf("| ID | Name           |Age | GPA  |\n");
    printf("+----+----------------+-----+------+\n");

    // In từng sinh viên
    for (int i = 0; i < n; i++) {
        printf("| %2d | %-14s | %3d | %4.2f |\n",
               students[i].id,
               students[i].name,
               students[i].age,
               students[i].gpa);
    }

    // In chân bảng
    printf("+----+----------------+-----+------+\n");

    return 0;
}
