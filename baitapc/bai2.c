#include <stdio.h>

#define MAX_STUDENTS 5

// Khai báo cấu trúc Student (giống bài 1)
typedef struct {
    int id;
    char name[50];
    int age;
    float gpa;
} Student;

// Hàm nhập danh sách sinh viên (tối đa MAX_STUDENTS)
void inputStudents(Student students[], int *n) {
    do {
        printf("Nhap so luong sinh vien (1-%d): ", MAX_STUDENTS);
        scanf("%d", n);
        if (*n < 1 || *n > MAX_STUDENTS) {
            printf("So luong khong hop le. Vui long nhap lai.\n");
        }
    } while (*n < 1 || *n > MAX_STUDENTS);

    for (int i = 0; i < *n; i++) {
        printf("\nSinh vien thu %d:\n", i + 1);

        printf("  ID: ");
        scanf("%d", &students[i].id);

        printf("  Name: ");
        // " %49[^\n]" bo qua ky tu trang truoc va doc den khi gap '\n'
        scanf(" %49[^\n]", students[i].name);

        printf("  Age: ");
        scanf("%d", &students[i].age);

        printf("  GPA: ");
        scanf("%f", &students[i].gpa);
    }
}

// Hàm in danh sách sinh viên dạng bảng
void printStudents(Student students[], int n) {
    printf("\nDanh sach sinh vien:\n");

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
    Student students[MAX_STUDENTS];
    int n;

    // Nhap danh sach sinh vien tu ban phim
    inputStudents(students, &n);

    // In danh sach sinh vien ra man hinh
    printStudents(students, n);

    return 0;
}

