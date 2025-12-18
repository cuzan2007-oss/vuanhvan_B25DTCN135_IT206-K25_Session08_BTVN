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

// Hàm in thông tin một sinh viên dạng bảng (1 dòng)
void printStudentRow(const Student *s) {
    printf("+----+----------------+-----+------+\n");
    printf("| ID | Name           |Age | GPA  |\n");
    printf("+----+----------------+-----+------+\n");
    printf("| %2d | %-14s | %3d | %4.2f |\n",
           s->id, s->name, s->age, s->gpa);
    printf("+----+----------------+-----+------+\n");
}

// Hàm đọc dữ liệu sinh viên từ file students.txt vào mảng
int loadFromFile(const char *filename, Student students[], int maxStudents) {
    FILE *f = fopen(filename, "r");
    if (f == NULL) {
        printf("Khong the mo file %s de doc.\n", filename);
        return 0;
    }

    char line[256];
    int count = 0;

    // Bỏ qua 3 dòng đầu (khung + tiêu đề)
    if (fgets(line, sizeof(line), f) == NULL) { fclose(f); return 0; } // +----...
    if (fgets(line, sizeof(line), f) == NULL) { fclose(f); return 0; } // | ID...
    if (fgets(line, sizeof(line), f) == NULL) { fclose(f); return 0; } // +----...

    while (fgets(line, sizeof(line), f) != NULL) {
        // Nếu gặp dòng bắt đầu bằng '+' thì coi như hết bảng
        if (line[0] == '+') {
            break;
        }

        if (count >= maxStudents) {
            break;
        }

        Student s;

        // Đọc theo định dạng: | id | name(đến ký tự '|') | age | gpa |
        if (sscanf(line, "| %d | %49[^|] | %d | %f |",
                   &s.id, s.name, &s.age, &s.gpa) == 4) {

            // Xóa khoảng trắng thừa ở cuối name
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

// Hàm nhập ID cần tìm từ bàn phím
int inputSearchId() {
    int id;
    printf("Nhap ID sinh vien can tim: ");
    scanf("%d", &id);
    return id;
}

/**
 * Tim sinh vien theo ID trong mang students.
 *
 * @param students Mang sinh vien can tim kiem.
 * @param n So luong sinh vien trong mang.
 * @param id ID can tim.
 * @return Chi so (index) cua sinh vien trong mang neu tim thay, -1 neu khong tim thay.
 */
int findStudentById(Student students[], int n, int id) {
    for (int i = 0; i < n; i++) {
        if (students[i].id == id) {
            return i;
        }
    }
    return -1;
}

int main() {
    Student students[MAX_STUDENTS];

    // Doc danh sach sinh vien tu file students.txt
    int n = loadFromFile("students.txt", students, MAX_STUDENTS);
    if (n <= 0) {
        printf("Khong co du lieu sinh vien hop le.\n");
        return 0;
    }

    // Nhap ID can tim
    int id = inputSearchId();

    // Tim sinh vien theo ID
    int index = findStudentById(students, n, id);
    if (index != -1) {
        printf("Tim thay sinh vien co ID %d:\n", id);
        printStudentRow(&students[index]);
    } else {
        printf("Khong tim thay\n");
    }

    return 0;
}

