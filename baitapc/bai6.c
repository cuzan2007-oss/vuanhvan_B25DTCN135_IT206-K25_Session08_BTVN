#include <stdio.h>

#define MAX_STUDENTS 50

// Khai báo cấu trúc Student (giống các bài trước)
typedef struct {
    int id;
    char name[50];
    int age;
    float gpa;
} Student;

// Hàm tính GPA trung bình của lớp
float calcAverageGpa(Student students[], int n) {
    if (n <= 0) {
        return 0.0f; // danh sách rỗng, trả về 0.0
    }

    float sum = 0.0f;
    for (int i = 0; i < n; i++) {
        sum += students[i].gpa;
    }
    return sum / n;
}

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

int main() {
    // 10 sinh viên giả lập với GPA khác nhau để kiểm thử
    Student students[10] = {
        {1,  "Nguyen Van A", 20, 2.5f},
        {2,  "Tran Thi B",   19, 3.0f},
        {3,  "Le Van C",     21, 3.2f},
        {4,  "Pham Thi D",   20, 3.8f},
        {5,  "Hoang Van E",  22, 1.9f},
        {6,  "Do Thi F",     19, 2.7f},
        {7,  "Vu Van G",     20, 3.9f},
        {8,  "Bui Thi H",    21, 2.1f},
        {9,  "Dang Van I",   22, 3.4f},
        {10, "Mai Thi K",    20, 2.9f}
    };

    int n = 10;

    // In danh sách sinh viên
    printf("Danh sach 10 sinh vien kiem thu:\n");
    printStudents(students, n);

    // Tinh GPA trung binh
    float avg = calcAverageGpa(students, n);
    printf("GPA trung binh cua lop: %.2f\n", avg);

    return 0;
}

