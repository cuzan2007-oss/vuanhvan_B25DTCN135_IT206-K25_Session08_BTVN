#include <stdio.h>
#include <string.h>

#define MAX_STUDENTS 100

// Khai báo cấu trúc Student
typedef struct {
    int id;
    char name[50];
    int age;
    float gpa;
} Student;

// In toàn bộ danh sách sinh viên dạng bảng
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

// In 1 sinh viên (dùng cho chức năng tra cứu)
void printStudentRow(const Student *s) {
    printf("+----+----------------+-----+------+\n");
    printf("| ID | Name           |Age | GPA  |\n");
    printf("+----+----------------+-----+------+\n");
    printf("| %2d | %-14s | %3d | %4.2f |\n",
           s->id, s->name, s->age, s->gpa);
    printf("+----+----------------+-----+------+\n");
}

// Nhập thông tin 1 sinh viên từ bàn phím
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

// Thêm sinh viên mới vào danh sách
// Trả về: 1 nếu thêm thành công, 0 nếu danh sách đầy, -1 nếu trùng ID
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

// Xóa sinh viên theo ID
// Trả về: 1 nếu xóa thành công, 0 nếu không tìm thấy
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

    // Dịch các phần tử phía sau lên
    for (int i = index; i < *n - 1; i++) {
        students[i] = students[i + 1];
    }

    (*n)--;
    return 1;
}

// Tìm sinh viên theo ID, trả về index hoặc -1 nếu không có
int findStudentById(Student students[], int n, int id) {
    for (int i = 0; i < n; i++) {
        if (students[i].id == id) {
            return i;
        }
    }
    return -1;
}

// Tính GPA trung bình lớp
float calcAverageGpa(Student students[], int n) {
    if (n <= 0) {
        return 0.0f;
    }

    float sum = 0.0f;
    for (int i = 0; i < n; i++) {
        sum += students[i].gpa;
    }
    return sum / n;
}

// Hoán đổi 2 sinh viên
void swapStudent(Student *a, Student *b) {
    Student tmp = *a;
    *a = *b;
    *b = tmp;
}

// Sắp xếp theo GPA giảm dần (bubble sort)
void sortByGpaDesc(Student students[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (students[j].gpa < students[j + 1].gpa) {
                swapStudent(&students[j], &students[j + 1]);
            }
        }
    }
}

// Đọc danh sách sinh viên từ file (định dạng bảng đã dùng trước đó)
int loadFromFile(const char *filename, Student students[], int maxStudents) {
    FILE *f = fopen(filename, "r");
    if (f == NULL) {
        printf("Khong the mo file %s de doc.\n", filename);
        return 0;
    }

    char line[256];
    int count = 0;

    // Bỏ qua 3 dòng đầu (khung + tiêu đề)
    if (fgets(line, sizeof(line), f) == NULL) { fclose(f); return 0; }
    if (fgets(line, sizeof(line), f) == NULL) { fclose(f); return 0; }
    if (fgets(line, sizeof(line), f) == NULL) { fclose(f); return 0; }

    while (fgets(line, sizeof(line), f) != NULL) {
        if (line[0] == '+') {
            break;
        }

        if (count >= maxStudents) {
            break;
        }

        Student s;
        if (sscanf(line, "| %d | %49[^|] | %d | %f |",
                   &s.id, s.name, &s.age, &s.gpa) == 4) {
            int len = (int)strlen(s.name);
            while (len > 0 && (s.name[len - 1] == ' ' || s.name[len - 1] == '\t')) {
                s.name[len - 1] = '\0';
                len--;
            }
            students[count++] = s;
        }
    }

    fclose(f);
    return count;
}

// Lưu danh sách sinh viên ra file (dạng bảng)
void saveToFile(const char *filename, Student students[], int n) {
    FILE *f = fopen(filename, "w");
    if (f == NULL) {
        printf("Khong the mo file %s de ghi.\n", filename);
        return;
    }

    fprintf(f, "+----+----------------+-----+------+\n");
    fprintf(f, "| ID | Name           |Age | GPA  |\n");
    fprintf(f, "+----+----------------+-----+------+\n");

    for (int i = 0; i < n; i++) {
        fprintf(f, "| %2d | %-14s | %3d | %4.2f |\n",
                students[i].id,
                students[i].name,
                students[i].age,
                students[i].gpa);
    }

    fprintf(f, "+----+----------------+-----+------+\n");
    fclose(f);

    printf("Da luu %d sinh vien vao file %s\n", n, filename);
}

// Khởi tạo 10 sinh viên giả lập để test
void initFakeStudents(Student students[], int *n) {
    static const Student demo[10] = {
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

    *n = 10;
    for (int i = 0; i < *n; i++) {
        students[i] = demo[i];
    }
}

int main() {
    Student students[MAX_STUDENTS];
    int n = 0;
    int choice;

    // Khởi tạo sẵn 10 sinh viên giả lập để test nhanh
    initFakeStudents(students, &n);

    do {
        printf("\n=== MENU QUAN LY SINH VIEN ===\n");
        printf("1. Xem danh sach sinh vien\n");
        printf("2. Them sinh vien moi\n");
        printf("3. Xoa sinh vien theo ID\n");
        printf("4. Tim sinh vien theo ID\n");
        printf("5. Sap xep theo GPA giam dan\n");
        printf("6. Tinh GPA trung binh lop\n");
        printf("7. Doc danh sach tu file\n");
        printf("8. Luu danh sach ra file\n");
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
            } else {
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
        } else if (choice == 4) {
            int id;
            printf("Nhap ID can tim: ");
            scanf("%d", &id);
            int index = findStudentById(students, n, id);
            if (index != -1) {
                printf("Tim thay sinh vien:\n");
                printStudentRow(&students[index]);
            } else {
                printf("Khong tim thay sinh vien co ID %d.\n", id);
            }
        } else if (choice == 5) {
            sortByGpaDesc(students, n);
            printf("Da sap xep theo GPA giam dan.\n");
            printStudents(students, n);
        } else if (choice == 6) {
            float avg = calcAverageGpa(students, n);
            printf("GPA trung binh lop: %.2f\n", avg);
        } else if (choice == 7) {
            char filename[100];
            printf("Nhap ten file can doc (vd: students.txt, classA.txt): ");
            scanf("%99s", filename);
            int loaded = loadFromFile(filename, students, MAX_STUDENTS);
            if (loaded > 0) {
                n = loaded;
                printf("Da doc %d sinh vien tu file %s.\n", n, filename);
            } else {
                printf("Khong doc duoc du lieu hop le tu file %s.\n", filename);
            }
        } else if (choice == 8) {
            char filename[100];
            printf("Nhap ten file can luu (vd: students.txt): ");
            scanf("%99s", filename);
            saveToFile(filename, students, n);
        } else if (choice == 0) {
            printf("Thoat chuong trinh.\n");
        } else {
            printf("Lua chon khong hop le.\n");
        }
    } while (choice != 0);

    return 0;
}
