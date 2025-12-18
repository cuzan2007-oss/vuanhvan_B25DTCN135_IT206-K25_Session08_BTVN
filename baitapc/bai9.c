#include <stdio.h>
#include <string.h>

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

// Hàm thêm sinh viên mới vào danh sách
// Trả về:
//  1 nếu thêm thành công
//  0 nếu danh sách đã đầy
// -1 nếu trùng ID
int addStudent(Student students[], int *n, int maxStudents, Student newStudent) {
    if (*n >= maxStudents) {
        return 0; // danh sách đầy
    }

    // Kiểm tra trùng ID
    for (int i = 0; i < *n; i++) {
        if (students[i].id == newStudent.id) {
            return -1; // trùng ID
        }
    }

    students[*n] = newStudent;
    (*n)++;
    return 1;
}

// Hàm xóa sinh viên theo ID
// Trả về:
//  1 nếu xóa thành công
//  0 nếu không tìm thấy ID
int deleteStudentById(Student students[], int *n, int id) {
    int index = -1;
    for (int i = 0; i < *n; i++) {
        if (students[i].id == id) {
            index = i;
            break;
        }
    }

    if (index == -1) {
        return 0; // không tìm thấy
    }

    // Dịch các phần tử phía sau lên trước
    for (int i = index; i < *n - 1; i++) {
        students[i] = students[i + 1];
    }

    (*n)--;
    return 1;
}

// Hàm nhập thông tin một sinh viên từ bàn phím
Student inputStudent() {
    Student s;
    printf("Nhap ID: ");
    scanf("%d", &s.id);

    printf("Nhap ten: ");
    scanf(" %49[^\n]", s.name);

    printf("Nhap tuoi: ");
    scanf("%d", &s.age);

    printf("Nhap GPA: ");
    scanf("%f", &s.gpa);

    return s;
}

int main() {
    Student students[MAX_STUDENTS] = {
        {1, "Nguyen Van A", 20, 3.2f},
        {2, "Tran Thi B",   19, 3.5f},
        {3, "Le Van C",     21, 2.9f}
    };
    int n = 3;

    int choice;
    do {
        printf("\n--- MENU QUAN LY SINH VIEN ---\n");
        printf("1. Xem danh sach sinh vien\n");
        printf("2. Them sinh vien moi\n");
        printf("3. Xoa sinh vien theo ID\n");
        printf("0. Thoat\n");
        printf("Chon: ");
        scanf("%d", &choice);

        if (choice == 1) {
            printStudents(students, n);
        } else if (choice == 2) {
            Student s = inputStudent();
            int result = addStudent(students, &n, MAX_STUDENTS, s);
            if (result == 1) {
                printf("Them sinh vien thanh cong.\n");
            } else if (result == 0) {
                printf("Danh sach da day, khong the them.\n");
            } else if (result == -1) {
                printf("Trung ID, khong the them.\n");
            }
        } else if (choice == 3) {
            int id;
            printf("Nhap ID can xoa: ");
            scanf("%d", &id);
            int result = deleteStudentById(students, &n, id);
            if (result == 1) {
                printf("Xoa sinh vien thanh cong.\n");
            } else {
                printf("Khong tim thay ID %d.\n", id);
            }
        }
    } while (choice != 0);

    return 0;
}
